#pragma once

// THE GAME (the "model"): Jacks or Better video poker.
// Stores state and enforces rules. It never prints or reads anything,
// so it has no console I/O and no UI library code at all.

#include "Deck.hpp"
#include "Hand.hpp"

#include <array>
#include <optional>
#include <string>

enum class Phase { Betting, Holding, GameOver };

enum class HandRank {
  Nothing,
  JacksOrBetter,
  TwoPair,
  ThreeOfAKind,
  Straight,
  Flush,
  FullHouse,
  FourOfAKind,
  StraightFlush,
  RoyalFlush
};

class VideoPoker {
public:
  static constexpr int HandSize = 5;
  static constexpr int MinBet = 1;
  static constexpr int MaxBet = 5;
  static constexpr int DefaultCredits = 100;

private:
  Deck deck_;
  std::optional<Deck> nextDeck_; // set only by tests; used for the next deal
  Hand hand_;
  std::array<bool, HandSize> held_{};
  int credits_;
  int bet_ = 0;
  Phase phase_ = Phase::Betting;
  HandRank lastResult_ = HandRank::Nothing;
  int lastPayout_ = 0;

public:
  explicit VideoPoker(int startingCredits = DefaultCredits);

  // --- ACTIONS: each returns false (and changes nothing) if not allowed ---
  bool deal(int bet);         // Betting -> Holding
  bool toggleHold(int index); // Holding only, index 0-4
  bool draw();                // Holding -> Betting (or GameOver); scores + pays
  bool restart(int startingCredits = DefaultCredits); // GameOver -> Betting

  // Testing hook: the next deal() uses this (stacked) deck instead of a
  // freshly shuffled one. Only allowed during Betting.
  bool setNextDeck(const Deck &stacked);

  // --- QUESTIONS: what a view needs to draw the screen ---
  Phase phase() const;
  int credits() const;
  int bet() const;
  int maxBet() const; // largest bet allowed right now: min(MaxBet, credits)
  const Hand &hand() const;
  bool isHeld(int index) const;
  HandRank lastResult() const;
  int lastPayout() const;

  // --- PURE FUNCTIONS: no state, easy to test ---
  static HandRank evaluate(const Hand &h);
  static int multiplier(HandRank r, int bet); // payout per credit bet
  static std::string rankName(HandRank r);    // "Full House", ...
};
