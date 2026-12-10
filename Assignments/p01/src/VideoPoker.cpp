#include "VideoPoker.hpp"

#include <algorithm>
#include <array>

VideoPoker::VideoPoker(int startingCredits) : credits_(startingCredits) {
  if (credits_ <= 0)
    phase_ = Phase::GameOver;
}

// ---------------------------------------------------------------- actions

bool VideoPoker::deal(int bet) {
  if (phase_ != Phase::Betting)
    return false;
  if (bet < MinBet || bet > MaxBet || bet > credits_)
    return false;

  Deck fresh;
  if (nextDeck_) {
    fresh = *nextDeck_;
    nextDeck_.reset();
  } else {
    fresh.shuffle();
  }
  if (fresh.size() < HandSize)
    return false;

  deck_ = fresh;
  bet_ = bet;
  credits_ -= bet; // the bet is taken right away
  hand_.clear();
  held_.fill(false);
  for (int i = 0; i < HandSize; i++)
    hand_.addCard(deck_.deal());

  lastResult_ = HandRank::Nothing;
  lastPayout_ = 0;
  phase_ = Phase::Holding;
  return true;
}

bool VideoPoker::toggleHold(int index) {
  if (phase_ != Phase::Holding)
    return false;
  if (index < 0 || index >= HandSize)
    return false;
  held_[index] = !held_[index];
  return true;
}

bool VideoPoker::draw() {
  if (phase_ != Phase::Holding)
    return false;

  int needed = (int)std::count(held_.begin(), held_.end(), false);
  if (needed > deck_.size())
    return false;

  for (int i = 0; i < HandSize; i++)
    if (!held_[i])
      hand_.replace(i, deck_.deal());

  lastResult_ = evaluate(hand_);
  lastPayout_ = bet_ * multiplier(lastResult_, bet_);
  credits_ += lastPayout_;
  phase_ = credits_ > 0 ? Phase::Betting : Phase::GameOver;
  return true;
}

bool VideoPoker::restart(int startingCredits) {
  if (phase_ != Phase::GameOver || startingCredits <= 0)
    return false;
  credits_ = startingCredits;
  bet_ = 0;
  hand_.clear();
  held_.fill(false);
  lastResult_ = HandRank::Nothing;
  lastPayout_ = 0;
  phase_ = Phase::Betting;
  return true;
}

bool VideoPoker::setNextDeck(const Deck &stacked) {
  if (phase_ != Phase::Betting)
    return false;
  nextDeck_ = stacked;
  return true;
}

// -------------------------------------------------------------- questions

Phase VideoPoker::phase() const { return phase_; }
int VideoPoker::credits() const { return credits_; }
int VideoPoker::bet() const { return bet_; }
int VideoPoker::maxBet() const { return std::min(MaxBet, credits_); }
const Hand &VideoPoker::hand() const { return hand_; }

bool VideoPoker::isHeld(int index) const {
  if (index < 0 || index >= HandSize)
    return false;
  return held_[index];
}

HandRank VideoPoker::lastResult() const { return lastResult_; }
int VideoPoker::lastPayout() const { return lastPayout_; }

// -------------------------------------------------------- pure functions

HandRank VideoPoker::evaluate(const Hand &h) {
  if (h.size() != HandSize)
    return HandRank::Nothing;

  std::array<int, 13> rankCount{};
  std::array<int, 4> suitCount{};
  for (int i = 0; i < HandSize; i++) {
    rankCount[h.at(i).getRank()]++;
    suitCount[h.at(i).getSuit()]++;
  }

  bool flush = std::count(suitCount.begin(), suitCount.end(), HandSize) == 1;


  std::array<int, 5> groups{};
  int g = 0;
  for (int c : rankCount)
    if (c > 0)
      groups[g++] = c;
  std::sort(groups.begin(), groups.begin() + g, std::greater<int>());

  bool straight = false;
  bool royalRanks = false;
  if (g == 5) {
    int lo = 12, hi = 0;
    for (int r = 0; r < 13; r++)
      if (rankCount[r] > 0) {
        lo = std::min(lo, r);
        hi = std::max(hi, r);
      }
    royalRanks = rankCount[0] && rankCount[9] && rankCount[10] &&
                 rankCount[11] && rankCount[12];
    straight = (hi - lo == 4) || royalRanks;
  }

  if (flush && royalRanks)
    return HandRank::RoyalFlush;
  if (flush && straight)
    return HandRank::StraightFlush;
  if (groups[0] == 4)
    return HandRank::FourOfAKind;
  if (groups[0] == 3 && groups[1] == 2)
    return HandRank::FullHouse;
  if (flush)
    return HandRank::Flush;
  if (straight)
    return HandRank::Straight;
  if (groups[0] == 3)
    return HandRank::ThreeOfAKind;
  if (groups[0] == 2 && groups[1] == 2)
    return HandRank::TwoPair;
  if (groups[0] == 2) {
    // Jacks or better: J(10) Q(11) K(12) A(0)
    for (int r = 0; r < 13; r++)
      if (rankCount[r] == 2)
        return (r == 0 || r >= 10) ? HandRank::JacksOrBetter
                                   : HandRank::Nothing;
  }
  return HandRank::Nothing;
}

int VideoPoker::multiplier(HandRank r, int bet) {
  switch (r) {
  case HandRank::RoyalFlush:    return bet == MaxBet ? 800 : 250;
  case HandRank::StraightFlush: return 50;
  case HandRank::FourOfAKind:   return 25;
  case HandRank::FullHouse:     return 9;
  case HandRank::Flush:         return 6;
  case HandRank::Straight:      return 4;
  case HandRank::ThreeOfAKind:  return 3;
  case HandRank::TwoPair:       return 2;
  case HandRank::JacksOrBetter: return 1;
  case HandRank::Nothing:       return 0;
  }
  return 0;
}

std::string VideoPoker::rankName(HandRank r) {
  switch (r) {
  case HandRank::RoyalFlush:    return "Royal Flush";
  case HandRank::StraightFlush: return "Straight Flush";
  case HandRank::FourOfAKind:   return "Four of a Kind";
  case HandRank::FullHouse:     return "Full House";
  case HandRank::Flush:         return "Flush";
  case HandRank::Straight:      return "Straight";
  case HandRank::ThreeOfAKind:  return "Three of a Kind";
  case HandRank::TwoPair:       return "Two Pair";
  case HandRank::JacksOrBetter: return "Jacks or Better";
  case HandRank::Nothing:       return "Nothing";
  }
  return "";
}
