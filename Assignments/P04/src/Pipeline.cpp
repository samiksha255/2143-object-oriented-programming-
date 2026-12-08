// Pipeline.cpp - a list of filters that is itself a filter (Composite).

#include "Pipeline.h"

#include <iostream>
#include <utility>

Pipeline::Pipeline(std::string label) : label_(std::move(label)) {}

void Pipeline::add(std::unique_ptr<Filter> f) {
    if (f)
        filters_.push_back(std::move(f));
}

void Pipeline::apply(Grid& pixels) {
    // A child may be a whole Pipeline; the virtual call handles that.
    for (const auto& f : filters_)
        f->apply(pixels);
}

std::string Pipeline::name() const {
    // e.g.  sketch[grayscale -> edgeDetect -> invert]   or   empty[]
    std::string result = label_ + "[";
    for (size_t i = 0; i < filters_.size(); ++i) {
        if (i > 0)
            result += " -> ";
        result += filters_[i]->name();   // nested pipelines name themselves
    }
    return result + "]";
}

void Pipeline::printSteps() const {
    std::cout << "FILTERS :";
    if (filters_.empty()) {
        std::cout << " (none)\n";
        return;
    }
    for (size_t i = 0; i < filters_.size(); ++i)
        std::cout << (i == 0 ? " " : " -> ") << filters_[i]->name();
    std::cout << "\n";
}

int Pipeline::size() const {
    return static_cast<int>(filters_.size());
}
