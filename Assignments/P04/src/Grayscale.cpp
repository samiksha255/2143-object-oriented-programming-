// Grayscale.cpp - ported from P03 to Matrix<Color>.

#include "Grayscale.h"

std::string Grayscale::name() const {
    return "grayscale";
}

// luminance() does the 0.299 / 0.587 / 0.114 math and rounds it.
void Grayscale::apply(Grid& pixels) {
    pixels.forEach([](Color& c) { c = Color::gray(c.luminance()); });
}
