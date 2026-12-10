#pragma once

#include "GameView.hpp"
#include "VideoPoker.hpp"

// A VIEW: shows the game with cout (ASCII only) and reads with getline.
class ConsoleView : public GameView {
private:
  VideoPoker &game; // uses the game, does not own it

  void showHand() const;
  void showResult() const;
  bool bettingTurn(); // false = quit
  bool holdingTurn(); // false = quit
  bool gameOverTurn(); // false = quit

public:
  explicit ConsoleView(VideoPoker &game);
  void run() override;
};
