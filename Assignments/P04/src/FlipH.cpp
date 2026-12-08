// FlipH.cpp - ported from P03 to Matrix<Color>.

#include "FlipH.h"

#include <utility>   // std::swap

std::string FlipH::name() const {
    return "flipH";
}

// Swap each pixel with its mirror in the same row, only up to the middle.
void FlipH::apply(Grid& pixels) {
    const int rows = pixels.rows();
    const int cols = pixels.cols();
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < cols / 2; ++c)
            std::swap(pixels(r, c), pixels(r, cols - 1 - c));
}
