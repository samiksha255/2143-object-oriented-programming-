// FilterFactory.cpp - the name -> filter registry, including presets.

#include "FilterFactory.h"

#include "Brighten.h"
#include "FlipH.h"
#include "FlipV.h"
#include "Grayscale.h"
#include "Invert.h"
#include "Kernel.h"
#include "KernelFilter.h"
#include "Pipeline.h"
#include "Rotate.h"

#include <stdexcept>

namespace {

// Builds a Creator for a kernel filter.
FilterFactory::Creator kernel(Kernel (*makeKernel)(), const std::string& label) {
    return [makeKernel, label](const Operation&) {
        return std::make_unique<KernelFilter>(makeKernel(), label);
    };
}

// Builds a Creator for a preset: a Pipeline (Composite) made of other
// registered filters. The steps are created through the factory itself
// when the preset is used, so a preset can contain any filter, even
// another preset.
FilterFactory::Creator preset(const std::string& label, std::vector<Operation> steps) {
    // Captured by value: this lambda runs long after preset() has returned,
    // so references to label and steps would be dangling by then.
    return [label, steps](const Operation&) {
        auto pipeline = std::make_unique<Pipeline>(label);
        for (const Operation& step : steps)
            pipeline->add(FilterFactory::create(step));
        return pipeline;   // unique_ptr<Pipeline> converts to unique_ptr<Filter>
    };
}

}  // namespace

const std::map<std::string, FilterFactory::Creator>& FilterFactory::registry() {
    static const std::map<std::string, Creator> table = {
        // P03 filters
        {"brighten",  [](const Operation& op) { return std::make_unique<Brighten>(op.value); }},
        {"flipH",     [](const Operation&) { return std::make_unique<FlipH>(); }},
        {"flipV",     [](const Operation&) { return std::make_unique<FlipV>(); }},
        {"grayscale", [](const Operation&) { return std::make_unique<Grayscale>(); }},
        {"invert",    [](const Operation&) { return std::make_unique<Invert>(); }},
        {"rotate",    [](const Operation& op) { return std::make_unique<Rotate>(op.value); }},

        // Kernel filters (Adapter)
        {"blur",       kernel(&Kernel::boxBlur, "blur")},
        {"gaussian",   kernel(&Kernel::gaussianBlur, "gaussian")},
        {"sharpen",    kernel(&Kernel::sharpen, "sharpen")},
        {"edgeDetect", kernel(&Kernel::edgeDetect, "edgeDetect")},
        {"emboss",     kernel(&Kernel::emboss, "emboss")},

        // Presets (Composite)
        {"sketch", preset("sketch", {{"grayscale", 0}, {"edgeDetect", 0}, {"invert", 0}})},
        {"soft",   preset("soft",   {{"gaussian", 0}, {"gaussian", 0}, {"brighten", 15}})},
        // My own: an old faded photo look. Soften, turn gray, lift the
        // shadows, then bring back a little edge detail.
        {"vintage", preset("vintage", {{"gaussian", 0}, {"grayscale", 0},
                                       {"brighten", 25}, {"sharpen", 0}})},
    };
    return table;
}

std::unique_ptr<Filter> FilterFactory::create(const Operation& op) {
    const auto& table = registry();
    auto it = table.find(op.name);
    if (it == table.end())
        throw std::invalid_argument("no filter named '" + op.name + "'");
    return it->second(op);
}

std::vector<std::string> FilterFactory::names() {
    std::vector<std::string> result;
    for (const auto& entry : registry())
        result.push_back(entry.first);
    return result;
}
