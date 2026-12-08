#pragma once
#include "Filter.h"

// Makes a photographic negative: every channel c becomes 255 - c.
// Applying it twice gives back the original image.
class Invert : public Filter {
public:
    void apply(Grid& pixels) override;
    std::string name() const override;   // "invert"
};
