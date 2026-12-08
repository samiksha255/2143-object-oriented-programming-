// Pipeline.cpp - owns a list of filters and runs them in order.

#include "Pipeline.h"

#include <iostream>
#include <utility>   // std::move

// Takes ownership of the filter. A unique_ptr can only be moved, not copied.
void Pipeline::add(std::unique_ptr<Filter> f) {
    if (f)
        filters_.push_back(std::move(f));
}

// Each call to apply() is virtual, so the right filter's version runs.
void Pipeline::run(Grid& pixels) const {
    for (const auto& f : filters_)
        f->apply(pixels);
}

// Prints  FILTERS : rotate(90) -> grayscale   or   FILTERS : (none)
void Pipeline::printSteps() const {
    std::cout << "FILTERS : ";
    if (filters_.empty()) {
        std::cout << "(none)\n";
        return;
    }
    for (size_t i = 0; i < filters_.size(); ++i) {
        if (i > 0)
            std::cout << " -> ";
        std::cout << filters_[i]->name();
    }
    std::cout << "\n";
}

int Pipeline::size() const {
    return static_cast<int>(filters_.size());
}
