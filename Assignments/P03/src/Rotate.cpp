// Rotate.cpp - turns the image clockwise by 0, 90, 180 or 270 degrees.

#include "Rotate.h"

#include <stdexcept>
#include <utility>   // std::move
#include <vector>

// The class checks its own rule, even though Args already checked it.
Rotate::Rotate(int degrees) : degrees_(degrees) {
    if (degrees_ != 0 && degrees_ != 90 && degrees_ != 180 && degrees_ != 270)
        throw std::invalid_argument("rotate must be 0, 90, 180, or 270 degrees, got "
                                    + std::to_string(degrees_));
}

std::string Rotate::name() const {
    return "rotate(" + std::to_string(degrees_) + ")";
}

void Rotate::apply(Grid& pixels) {
    if (degrees_ == 0 || pixels.empty())
        return;

    const size_t H = pixels.size();      // old rows
    const size_t W = pixels[0].size();   // old columns

    // 90 and 270 swap the shape: W rows by H columns.
    const bool turnsSideways = (degrees_ == 90 || degrees_ == 270);
    const size_t rows = turnsSideways ? W : H;
    const size_t cols = turnsSideways ? H : W;

    Grid result(rows, std::vector<Pixel>(cols));

    for (size_t row = 0; row < H; ++row) {
        for (size_t col = 0; col < W; ++col) {
            const Pixel& p = pixels[row][col];
            if (degrees_ == 90)
                result[col][H - 1 - row] = p;
            else if (degrees_ == 180)
                result[H - 1 - row][W - 1 - col] = p;
            else   // 270
                result[W - 1 - col][row] = p;
        }
    }

    pixels = std::move(result);
}
