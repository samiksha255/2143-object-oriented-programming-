// FlipV.cpp - mirrors the image top to bottom.

#include "FlipV.h"

#include <utility>   // std::swap

std::string FlipV::name() const {
    return "flipV";
}

// Swap whole rows: the first with the last, the second with the second last,
// and so on up to the middle. Swapping two vectors is cheap (no pixel copies).
void FlipV::apply(Grid& pixels) {
    const size_t height = pixels.size();
    for (size_t row = 0; row < height / 2; ++row)
        std::swap(pixels[row], pixels[height - 1 - row]);
}
