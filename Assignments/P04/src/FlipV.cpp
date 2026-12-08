// FlipV.cpp - ported from P03 to Matrix<Color>.

#include "FlipV.h"

#include <utility>   // std::swap

std::string FlipV::name() const {
    return "flipV";
}

// A Matrix has no row objects to swap, so swap pixel by pixel,
// top half with bottom half.
void FlipV::apply(Grid& pixels) {
    const int rows = pixels.rows();
    const int cols = pixels.cols();
    for (int r = 0; r < rows / 2; ++r)
        for (int c = 0; c < cols; ++c)
            std::swap(pixels(r, c), pixels(rows - 1 - r, c));
}
