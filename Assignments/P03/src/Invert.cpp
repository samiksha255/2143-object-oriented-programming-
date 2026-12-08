// Invert.cpp - photographic negative.

#include "Invert.h"

std::string Invert::name() const {
    return "invert";
}

void Invert::apply(Grid& pixels) {
    for (auto& row : pixels) {
        for (Pixel& p : row) {
            p.r = 255 - p.r;
            p.g = 255 - p.g;
            p.b = 255 - p.b;
        }
    }
}
