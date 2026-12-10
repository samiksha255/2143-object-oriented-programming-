#pragma once

#include "GameView.hpp"
#include "VideoPoker.hpp"

// A VIEW: shows the same game with FTXUI.
class TuiView : public GameView {
private:
  VideoPoker &game;

public:
  explicit TuiView(VideoPoker &game);
  void run() override;
};
