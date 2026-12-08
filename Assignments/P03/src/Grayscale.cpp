// Grayscale.cpp - moved here from P02's Image::toGrayscale.

#include "Grayscale.h"

std::string Grayscale::name() const {
    return "grayscale";
}

// Luminance formula: green counts the most because our eyes see it best.
void Grayscale::apply(Grid& pixels) {
    for (auto& row : pixels) {
        for (Pixel& p : row) {
            int gray = static_cast<int>(0.299 * p.r + 0.587 * p.g + 0.114 * p.b);
            p.r = gray;
            p.g = gray;
            p.b = gray;
        }
    }
}
