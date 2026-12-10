#include "Tests.hpp"

#include "VideoPoker.hpp"

#include <initializer_list>
#include <stdexcept>
#include <iostream>
#include <string>
#include <vector>

namespace {

int failures = 0;

void check(bool ok, const std::string &name) {
  std::cout << (ok ? "PASS  " : "FAIL  ") << name << '\n';
  if (!ok)
    failures++;
}

// Ranks (Ace is 0) and suits (card value = suit * 13 + rank).
enum Rank { A = 0, R2, R3, R4, R5, R6, R7, R8, R9, R10, J, Q, K };
enum Suit { Clubs = 0, Diamonds = 1, Hearts = 2, Spades = 3 };

struct C {
  int rank;
  int suit;
};

Card card(const C &c) { return Card(c.suit * 13 + c.rank); }

std::vector<Card> cards(std::initializer_list<C> list) {
  std::vector<Card> out;
  for (const C &c : list)
    out.push_back(card(c));
  return out;
}

Hand makeHand(std::initializer_list<C> list) {
  Hand h;
  for (const C &c : list)
    h.addCard(card(c));
  return h;
}

HandRank rankOf(std::initializer_list<C> list) {
  return VideoPoker::evaluate(makeHand(list));
}

// ---------------------------------------------------------------- tests

void testEveryHandRank() {
  check(rankOf({{R2, Clubs}, {R5, Diamonds}, {R9, Hearts}, {J, Spades}, {K, Clubs}}) ==
            HandRank::Nothing,
        "evaluate: 2 5 9 J K mixed -> Nothing");
  check(rankOf({{J, Clubs}, {J, Hearts}, {R3, Diamonds}, {R7, Spades}, {R9, Clubs}}) ==
            HandRank::JacksOrBetter,
        "evaluate: pair of Jacks -> JacksOrBetter");
  check(rankOf({{R4, Clubs}, {R4, Hearts}, {R9, Diamonds}, {R9, Spades}, {K, Clubs}}) ==
            HandRank::TwoPair,
        "evaluate: 4 4 9 9 K -> TwoPair");
  check(rankOf({{R8, Clubs}, {R8, Hearts}, {R8, Diamonds}, {R2, Spades}, {K, Clubs}}) ==
            HandRank::ThreeOfAKind,
        "evaluate: three 8s -> ThreeOfAKind");
  check(rankOf({{R5, Clubs}, {R6, Hearts}, {R7, Diamonds}, {R8, Spades}, {R9, Clubs}}) ==
            HandRank::Straight,
        "evaluate: 5-6-7-8-9 mixed suits -> Straight");
  check(rankOf({{R2, Hearts}, {R5, Hearts}, {R7, Hearts}, {J, Hearts}, {K, Hearts}}) ==
            HandRank::Flush,
        "evaluate: five hearts, no run -> Flush");
  check(rankOf({{R3, Clubs}, {R3, Hearts}, {R3, Diamonds}, {Q, Spades}, {Q, Clubs}}) ==
            HandRank::FullHouse,
        "evaluate: 3 3 3 Q Q -> FullHouse");
  check(rankOf({{R9, Clubs}, {R9, Hearts}, {R9, Diamonds}, {R9, Spades}, {R2, Clubs}}) ==
            HandRank::FourOfAKind,
        "evaluate: four 9s -> FourOfAKind");
  check(rankOf({{R5, Spades}, {R6, Spades}, {R7, Spades}, {R8, Spades}, {R9, Spades}}) ==
            HandRank::StraightFlush,
        "evaluate: 5-9 of spades -> StraightFlush");
  check(rankOf({{R10, Hearts}, {J, Hearts}, {Q, Hearts}, {K, Hearts}, {A, Hearts}}) ==
            HandRank::RoyalFlush,
        "evaluate: 10-A of hearts -> RoyalFlush");
}

void testPairs() {
  check(rankOf({{R10, Clubs}, {R10, Hearts}, {R3, Diamonds}, {R7, Spades}, {R9, Clubs}}) ==
            HandRank::Nothing,
        "evaluate: pair of 10s -> Nothing");
  check(rankOf({{J, Clubs}, {J, Hearts}, {R3, Diamonds}, {R7, Spades}, {R9, Clubs}}) ==
            HandRank::JacksOrBetter,
        "evaluate: pair of Jacks -> JacksOrBetter");
  check(rankOf({{A, Clubs}, {A, Hearts}, {R3, Diamonds}, {R7, Spades}, {R9, Clubs}}) ==
            HandRank::JacksOrBetter,
        "evaluate: pair of Aces -> JacksOrBetter");
  check(rankOf({{Q, Clubs}, {Q, Hearts}, {R3, Diamonds}, {R7, Spades}, {R9, Clubs}}) ==
            HandRank::JacksOrBetter,
        "evaluate: pair of Queens -> JacksOrBetter");
  check(rankOf({{K, Clubs}, {K, Hearts}, {R3, Diamonds}, {R7, Spades}, {R9, Clubs}}) ==
            HandRank::JacksOrBetter,
        "evaluate: pair of Kings -> JacksOrBetter");
}

void testStraights() {
  check(rankOf({{A, Clubs}, {R2, Hearts}, {R3, Diamonds}, {R4, Spades}, {R5, Clubs}}) ==
            HandRank::Straight,
        "evaluate: A-2-3-4-5 -> Straight (ace low)");
  check(rankOf({{R10, Clubs}, {J, Hearts}, {Q, Diamonds}, {K, Spades}, {A, Clubs}}) ==
            HandRank::Straight,
        "evaluate: 10-J-Q-K-A mixed suits -> Straight (ace high)");
  check(rankOf({{Q, Clubs}, {K, Hearts}, {A, Diamonds}, {R2, Spades}, {R3, Clubs}}) ==
            HandRank::Nothing,
        "evaluate: Q-K-A-2-3 -> NOT a straight");
  check(rankOf({{A, Hearts}, {R2, Hearts}, {R3, Hearts}, {R4, Hearts}, {R5, Hearts}}) ==
            HandRank::StraightFlush,
        "evaluate: A-2-3-4-5 same suit -> StraightFlush, not Royal");
  check(rankOf({{R9, Clubs}, {R10, Hearts}, {J, Diamonds}, {Q, Spades}, {K, Clubs}}) ==
            HandRank::Straight,
        "evaluate: 9-10-J-Q-K -> Straight");
}

void testPayouts() {
  check(VideoPoker::multiplier(HandRank::RoyalFlush, 5) * 5 == 4000,
        "payout: royal flush at bet 5 pays 4000");
  for (int bet = 1; bet <= 4; bet++)
    check(VideoPoker::multiplier(HandRank::RoyalFlush, bet) * bet == 250 * bet,
          "payout: royal flush at bet " + std::to_string(bet) + " pays " +
              std::to_string(250 * bet));

  struct Row {
    HandRank rank;
    int perCredit;
  };
  const Row table[] = {
      {HandRank::StraightFlush, 50}, {HandRank::FourOfAKind, 25},
      {HandRank::FullHouse, 9},      {HandRank::Flush, 6},
      {HandRank::Straight, 4},       {HandRank::ThreeOfAKind, 3},
      {HandRank::TwoPair, 2},        {HandRank::JacksOrBetter, 1},
      {HandRank::Nothing, 0}};
  bool all = true;
  for (const Row &row : table)
    for (int bet = 1; bet <= 5; bet++)
      if (VideoPoker::multiplier(row.rank, bet) != row.perCredit)
        all = false;
  check(all, "payout: every other row of the table is bet-independent");

  check(VideoPoker::rankName(HandRank::FullHouse) == "Full House",
        "rankName: FullHouse -> \"Full House\"");
}

// Deck order: first 5 are the deal, next ones are the replacements.
void testHeldCardsSurviveDraw() {
  VideoPoker g;
  g.setNextDeck(Deck(cards({{K, Hearts}, {K, Spades}, {R4, Diamonds}, {R9, Clubs},
                            {R2, Hearts}, {K, Clubs}, {R7, Spades}, {R3, Diamonds}})));
  check(g.deal(5), "draw test: deal(5) accepted");
  check(g.credits() == 95, "draw test: bet subtracted immediately");
  check(g.toggleHold(0) && g.toggleHold(1), "draw test: hold cards 0 and 1");
  check(g.isHeld(0) && g.isHeld(1) && !g.isHeld(2), "draw test: isHeld reports holds");
  check(g.draw(), "draw test: draw accepted");

  const Hand &h = g.hand();
  check(h.at(0).getValue() == card({K, Hearts}).getValue() &&
            h.at(1).getValue() == card({K, Spades}).getValue(),
        "draw test: held cards survive draw()");
  check(h.at(2).getValue() == card({K, Clubs}).getValue() &&
            h.at(3).getValue() == card({R7, Spades}).getValue() &&
            h.at(4).getValue() == card({R3, Diamonds}).getValue(),
        "draw test: unheld cards replaced from the same deck, in order");
  check(g.lastResult() == HandRank::ThreeOfAKind, "draw test: result is ThreeOfAKind");
  check(g.lastPayout() == 15, "draw test: bet 5 x 3 = 15 paid");
  check(g.credits() == 110, "draw test: 95 + 15 = 110 credits");
  check(g.phase() == Phase::Betting, "draw test: back to Betting");
}

void testToggleHoldOffAgain() {
  VideoPoker g;
  g.deal(1);
  g.toggleHold(2);
  g.toggleHold(2);
  check(!g.isHeld(2), "toggleHold twice turns the hold back off");
}

void testRoyalPlay() {
  VideoPoker g;
  g.setNextDeck(Deck(cards({{R10, Spades}, {J, Spades}, {Q, Spades}, {K, Spades}, {A, Spades}})));
  g.deal(5);
  for (int i = 0; i < 5; i++)
    g.toggleHold(i);
  g.draw();
  check(g.lastResult() == HandRank::RoyalFlush && g.lastPayout() == 4000,
        "play: royal flush at bet 5 pays 4000 through the game");
  check(g.credits() == 95 + 4000, "play: credits updated after royal flush");
}

void testPhaseEnforcement() {
  VideoPoker g;
  check(!g.draw(), "phase: draw() refused during Betting");
  check(!g.toggleHold(0), "phase: toggleHold() refused during Betting");
  check(g.credits() == 100 && g.phase() == Phase::Betting,
        "phase: refused calls change nothing");

  check(!g.deal(0), "bet: 0 refused");
  check(!g.deal(6), "bet: 6 refused");
  check(!g.deal(-1), "bet: negative refused");
  check(g.credits() == 100 && g.phase() == Phase::Betting,
        "bet: bad bets change nothing");

  check(g.deal(3), "phase: deal(3) accepted");
  check(g.phase() == Phase::Holding && g.hand().size() == 5, "phase: Holding with 5 cards");
  check(!g.deal(3), "phase: deal() refused during Holding");
  check(!g.toggleHold(5) && !g.toggleHold(-1), "phase: toggleHold out of range refused");
  check(!g.restart(), "phase: restart() refused unless GameOver");

  check(g.draw(), "phase: draw() accepted during Holding");
  check(!g.draw(), "phase: second draw() refused");
}

void testNotEnoughCredits() {
  VideoPoker g(3);
  check(g.maxBet() == 3, "bet: maxBet is capped by credits");
  check(!g.deal(4), "bet: cannot bet more than credits");
  check(g.credits() == 3 && g.phase() == Phase::Betting, "bet: refused bet changes nothing");
  check(g.deal(3), "bet: betting all credits is allowed");
  check(g.credits() == 0, "bet: credits hit 0 while holding");
}

void testGameOver() {
  VideoPoker g(1);
  g.setNextDeck(Deck(cards({{R2, Clubs}, {R5, Diamonds}, {R9, Hearts}, {J, Spades}, {K, Clubs},
                            {R3, Clubs}, {R6, Diamonds}, {R8, Hearts}, {R10, Spades}, {R4, Clubs}})));
  g.deal(1);
  g.draw();
  check(g.lastResult() == HandRank::Nothing && g.lastPayout() == 0,
        "game over: losing hand pays 0");
  check(g.credits() == 0 && g.phase() == Phase::GameOver,
        "game over: phase is GameOver at 0 credits");
  check(!g.deal(1), "game over: deal() refused");
  check(g.restart(50) && g.credits() == 50 && g.phase() == Phase::Betting,
        "game over: restart(50) works");
}

void testBreakEven() {
  VideoPoker g;
  g.setNextDeck(Deck(cards({{J, Clubs}, {J, Hearts}, {R3, Diamonds}, {R7, Spades}, {R9, Clubs}})));
  g.deal(2);
  for (int i = 0; i < 5; i++)
    g.toggleHold(i);
  g.draw();
  check(g.lastResult() == HandRank::JacksOrBetter && g.credits() == 100,
        "payout: Jacks or Better returns the bet (no profit)");
}

void testHandClass() {
  Hand h;
  bool threw = false;
  try {
    h.at(0);
  } catch (const std::out_of_range &) {
    threw = true;
  }
  check(threw, "Hand::at throws std::out_of_range on a bad index");
  h.addCard(Card(0));
  check(h.size() == 1, "Hand::addCard grows the hand");
  h.clear();
  check(h.size() == 0, "Hand::clear empties the hand");
}

} // namespace

int runTests() {
  failures = 0;
  testEveryHandRank();
  testPairs();
  testStraights();
  testPayouts();
  testHeldCardsSurviveDraw();
  testToggleHoldOffAgain();
  testRoyalPlay();
  testPhaseEnforcement();
  testNotEnoughCredits();
  testGameOver();
  testBreakEven();
  testHandClass();

  std::cout << '\n'
            << (failures == 0 ? "All tests passed." : std::to_string(failures) + " test(s) FAILED.")
            << '\n';
  return failures == 0 ? 0 : 1;
}
