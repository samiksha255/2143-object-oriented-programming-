#include "ConsoleView.hpp"

#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

// True only if the WHOLE string is one integer ("12", " 3 "), not "3x".
bool parseInt(const std::string &s, int &out) {
  std::istringstream iss(s);
  return (iss >> out) && (iss >> std::ws).eof();
}

// Splits "1 2  3" into numbers. Returns false if any token is not an integer.
bool parseInts(const std::string &line, std::vector<int> &out) {
  std::istringstream iss(line);
  std::string tok;
  while (iss >> tok) {
    int v;
    if (!parseInt(tok, v))
      return false;
    out.push_back(v);
  }
  return true;
}

bool isQuit(const std::string &s) { return s == "q" || s == "Q"; }

} // namespace

ConsoleView::ConsoleView(VideoPoker &game) : game(game) {}

void ConsoleView::showHand() const {
  std::cout << "  ";
  for (int i = 0; i < game.hand().size(); i++)
    std::cout << '[' << i + 1 << "] " << game.hand().at(i).toString()
              << (game.isHeld(i) ? "*" : " ") << "  ";
  std::cout << '\n';
}

void ConsoleView::showResult() const {
  if (game.lastResult() == HandRank::Nothing)
    std::cout << "No win. ";
  else
    std::cout << VideoPoker::rankName(game.lastResult()) << "! Pays "
              << game.lastPayout() << ". ";
  std::cout << "  Credits: " << game.credits() << '\n';
}

bool ConsoleView::bettingTurn() {
  std::cout << "Credits: " << game.credits() << "   Bet (1-" << game.maxBet()
            << ", q to quit): ";
  std::string line;
  if (!std::getline(std::cin, line) || isQuit(line))
    return false;

  int bet;
  if (!parseInt(line, bet)) {
    std::cout << "  Please type a number from 1 to " << game.maxBet() << ".\n";
    return true;
  }
  // The GAME decides whether the bet is legal; the view just reports it.
  if (!game.deal(bet))
    std::cout << "  Bet must be 1 to " << game.maxBet()
              << " (you can't bet more than your credits).\n";
  else
    showHand();
  return true;
}

bool ConsoleView::holdingTurn() {
  std::cout << "Toggle holds (e.g. \"1 2\"), or press Enter to draw: ";
  std::string line;
  if (!std::getline(std::cin, line))
    return false;
  if (isQuit(line)) // quitting mid-hand is allowed; the bet stays spent
    return false;

  std::vector<int> picks;
  if (!parseInts(line, picks)) {
    std::cout << "  Please type card numbers 1-5 separated by spaces.\n";
    return true;
  }

  if (picks.empty()) { // plain Enter = draw
    game.draw();
    showHand();
    showResult();
    return true;
  }

  // Check every number first so a typo doesn't half-apply the line.
  for (int p : picks)
    if (p < 1 || p > VideoPoker::HandSize) {
      std::cout << "  Card numbers must be 1 to " << VideoPoker::HandSize << ".\n";
      return true;
    }
  for (int p : picks)
    game.toggleHold(p - 1);
  showHand();
  return true;
}

bool ConsoleView::gameOverTurn() {
  std::cout << "Out of credits. GAME OVER.\nPlay again? (y/n): ";
  std::string line;
  if (!std::getline(std::cin, line) || (line != "y" && line != "Y"))
    return false;
  game.restart();
  return true;
}

void ConsoleView::run() {
  std::cout << "=== VIDEO POKER (Jacks or Better) ===\n";
  while (true) {
    bool keepGoing = true;
    switch (game.phase()) {
    case Phase::Betting:  keepGoing = bettingTurn();  break;
    case Phase::Holding:  keepGoing = holdingTurn();  break;
    case Phase::GameOver: keepGoing = gameOverTurn(); break;
    }
    if (!keepGoing)
      return;
  }
}
