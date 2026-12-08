// FlipH.cpp - mirrors the image left to right.

#include "FlipH.h"

#include <utility>   // std::swap

std::string FlipH::name() const {
    return "flipH";
}

// Swap each pixel with its mirror in the same row. Stop at the middle,
// or the second half would swap everything back. With an odd width the
// middle column stays where it is.
void FlipH::apply(Grid& pixels) {
    for (auto& row : pixels) {
        const size_t width = row.size();
        for (size_t col = 0; col < width / 2; ++col)
            std::swap(row[col], row[width - 1 - col]);
    }
}
