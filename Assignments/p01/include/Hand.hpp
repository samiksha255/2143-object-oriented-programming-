#pragma once

#include "Card.hpp"

#include <vector>

// A Hand HAS cards (composition). It is not a Deck and not a vector.
class Hand {
private:
  std::vector<Card> cards_;

public:
  void addCard(const Card &c);
  void replace(int i, const Card &c); // throws std::out_of_range on bad index
  void clear();

  int size() const;
  const Card &at(int i) const; // throws std::out_of_range on bad index
};
