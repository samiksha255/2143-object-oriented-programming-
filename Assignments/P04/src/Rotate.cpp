// Rotate.cpp - ported from P03 to Matrix<Color>. Turns clockwise.

#include "Rotate.h"

#include <stdexcept>
#include <utility>

Rotate::Rotate(int degrees) : degrees_(degrees) {
    if (degrees_ != 0 && degrees_ != 90 && degrees_ != 180 && degrees_ != 270)
        throw std::invalid_argument("Rotate: degrees must be 0, 90, 180, or 270");
}

std::string Rotate::name() const {
    return "rotate(" + std::to_string(degrees_) + ")";
}

void Rotate::apply(Grid& pixels) {
    if (degrees_ == 0 || pixels.empty())
        return;

    const int H = pixels.rows();   // old rows
    const int W = pixels.cols();   // old columns

    // 90 and 270 swap the shape: W rows by H columns.
    const bool turnsSideways = (degrees_ == 90 || degrees_ == 270);
    Grid result(turnsSideways ? W : H, turnsSideways ? H : W);

    for (int row = 0; row < H; ++row) {
        for (int col = 0; col < W; ++col) {
            const Color& p = pixels(row, col);
            if (degrees_ == 90)
                result(col, H - 1 - row) = p;
            else if (degrees_ == 180)
                result(H - 1 - row, W - 1 - col) = p;
            else   // 270
                result(W - 1 - col, row) = p;
        }
    }

    pixels = std::move(result);
}
