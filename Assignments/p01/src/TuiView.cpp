#include "TuiView.hpp"

#include <ftxui/component/component.hpp>
#include <ftxui/component/event.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>

#include <string>

using namespace ftxui;

namespace {

// Drawing is pure presentation, so these helpers live in the view file.
Element drawCard(const Card &card, bool selected, bool held) {
  Color c = card.isRed() ? Color::Red : Color::White;
  std::string s = card.suitSymbol();
  Element body = vbox({hbox({text(card.rankSymbol()), filler(), text(s)}),
                       filler(),
                       text(s) | bold | center,
                       filler(),
                       hbox({text(s), filler(), text(card.rankSymbol())})}) |
                 color(c) | size(WIDTH, EQUAL, 9) | size(HEIGHT, EQUAL, 7);
  body = selected ? body | borderDouble : body | border;
  return vbox({body, held ? text("HOLD") | bold | color(Color::Yellow) | center
                          : text("    ")});
}

Element drawCardBack() {
  return vbox({text("░░░░░░░") | dim, text("░░░░░░░") | dim, text("░░░░░░░") | dim,
               text("░░░░░░░") | dim, text("░░░░░░░") | dim}) |
             size(WIDTH, EQUAL, 9) | size(HEIGHT, EQUAL, 7) | border;
}

std::string resultMessage(const VideoPoker &g) {
  if (g.lastResult() == HandRank::Nothing)
    return "No win.";
  return VideoPoker::rankName(g.lastResult()) + "!  Pays " +
         std::to_string(g.lastPayout()) + ".";
}

std::string keyHelp(Phase p) {
  switch (p) {
  case Phase::Betting:  return "↑ ↓ Bet    ENTER Deal    Q Quit";
  case Phase::Holding:  return "← → Move    SPACE Hold    ENTER Draw    Q Quit";
  case Phase::GameOver: return "R Play again    Q Quit";
  }
  return "";
}

} // namespace

TuiView::TuiView(VideoPoker &game) : game(game) {}

void TuiView::run() {
  auto screen = ScreenInteractive::Fullscreen();

  // View-only state: where the cursor is, what bet is chosen, what to say.
  int selected = 0;
  int chosenBet = 1;
  std::string message = "Choose your bet and press ENTER to deal.";

  // RENDERER: only READS from the game. It never changes anything.
  auto renderer = Renderer([&] {
    Elements cards;
    for (int i = 0; i < VideoPoker::HandSize; i++) {
      if (game.hand().size() == VideoPoker::HandSize)
        cards.push_back(drawCard(game.hand().at(i),
                                 game.phase() == Phase::Holding && i == selected,
                                 game.isHeld(i)));
      else
        cards.push_back(drawCardBack());
      if (i != VideoPoker::HandSize - 1)
        cards.push_back(text(" "));
    }

    std::string betText = game.phase() == Phase::Holding
                              ? "Bet: " + std::to_string(game.bet())
                              : "Next bet: " + std::to_string(chosenBet);

    return vbox({text("VIDEO POKER - Jacks or Better") | bold | center,
                 separator(),
                 hbox(std::move(cards)) | center,
                 separator(),
                 text(message) | bold | center,
                 separator(),
                 hbox({text("Credits: " + std::to_string(game.credits())) | bold,
                       filler(), text(betText)}),
                 separator(),
                 text(keyHelp(game.phase())) | dim | center}) |
           border | size(WIDTH, EQUAL, 60) | center;
  });

  // EVENT HANDLER: each key becomes ONE call into the game. No rules here.
  auto app = CatchEvent(renderer, [&](Event e) {
    if (e == Event::Character('q') || e == Event::Character('Q')) {
      screen.Exit();
      return true;
    }

    switch (game.phase()) {
    case Phase::Betting:
      if (e == Event::ArrowUp && chosenBet < game.maxBet()) {
        chosenBet++;
        return true;
      }
      if (e == Event::ArrowDown && chosenBet > VideoPoker::MinBet) {
        chosenBet--;
        return true;
      }
      if (e == Event::Return) {
        if (chosenBet > game.maxBet())
          chosenBet = game.maxBet();
        if (game.deal(chosenBet)) {
          selected = 0;
          message = "Select cards to hold, then draw.";
        } else {
          message = "Not enough credits for that bet.";
        }
        return true;
      }
      break;

    case Phase::Holding:
      if (e == Event::ArrowLeft) {
        selected = (selected + VideoPoker::HandSize - 1) % VideoPoker::HandSize;
        return true;
      }
      if (e == Event::ArrowRight) {
        selected = (selected + 1) % VideoPoker::HandSize;
        return true;
      }
      if (e == Event::Character(' ')) {
        game.toggleHold(selected);
        return true;
      }
      if (e == Event::Return) {
        game.draw();
        message = resultMessage(game);
        if (game.phase() == Phase::GameOver)
          message += "  Out of credits - GAME OVER.";
        if (chosenBet > game.maxBet() && game.maxBet() > 0)
          chosenBet = game.maxBet();
        return true;
      }
      break;

    case Phase::GameOver:
      if (e == Event::Character('r') || e == Event::Character('R')) {
        game.restart();
        chosenBet = 1;
        message = "New game. Choose your bet and press ENTER to deal.";
        return true;
      }
      break;
    }
    return false;
  });

  screen.Loop(app);
}
