// Invert.cpp - ported from P03 to Matrix<Color>.

#include "Invert.h"

std::string Invert::name() const {
    return "invert";
}

// White minus the color gives 255 - c on every channel.
void Invert::apply(Grid& pixels) {
    const Color white(255, 255, 255);
    pixels.forEach([&white](Color& c) { c = white - c; });
}
