// Tests.cpp — unit tests for Matrix, Color, Kernel, and Pipeline.
//
// The tests marked PROVIDED are written for you; they fail until your
// code is right, so use them as a checklist. Then write your own in the
// YOUR TESTS section (see the README for how many and what kind).
//
//   ./build/imgtool --test

#include "Tests.h"

#include "Color.h"
#include "FilterFactory.h"
#include "Kernel.h"
#include "Matrix.h"
#include "Image.h"
#include "Pipeline.h"
#include "Test.h"

#include <sstream>
#include <stdexcept>
#include <string>

namespace {

void provided(TestReport& t) {
    // ---- Matrix<int> ----
    Matrix<int> m(2, 3, {1, 2, 3,
                         4, 5, 6});
    t.check("Matrix rows", m.rows(), 2);
    t.check("Matrix cols", m.cols(), 3);
    t.check("Matrix at(1, 2)", m.at(1, 2), 6);
    t.checkThrows<std::out_of_range>("Matrix at(2, 0) throws", [&] { m.at(2, 0); });
    t.checkThrows<std::invalid_argument>("Matrix wrong value count throws",
                                         [] { Matrix<int>(2, 2, {1, 2, 3}); });

    Matrix<int> doubled = m;
    doubled.forEach([](int& x) { x *= 2; });
    t.check("Matrix forEach doubles", doubled, Matrix<int>(2, 3, {2, 4, 6, 8, 10, 12}));

    // ---- Color ----
    t.check("Color clamps in constructor", Color(300, -5, 128), Color(255, 0, 128));
    t.check("Color + int clamps", Color(250, 10, 0) + 10, Color(255, 20, 10));
    t.check("Color * 0.5", Color(200, 100, 51) * 0.5, Color(100, 50, 26));
    t.check("Color fromHex", Color::fromHex("#ff8000"), Color(255, 128, 0));
    t.checkThrows<std::invalid_argument>("Color fromHex bad input throws",
                                         [] { Color::fromHex("#ff80"); });
    t.check("Color operator[] green", Color(1, 2, 3)[1], 2);

    // ---- Kernel ----
    t.checkNear("sharpen sums to 1", Kernel::sharpen().sum(), 1.0);
    t.checkNear("edgeDetect sums to 0", Kernel::edgeDetect().sum(), 0.0);
    t.checkThrows<std::invalid_argument>("2x2 kernel throws",
                                         [] { Kernel(Matrix<double>(2, 2)); });

    // ---- Pipeline (Composite) ----
    auto inner = std::make_unique<Pipeline>("inner");
    inner->add(FilterFactory::create({"invert", 0}));
    Pipeline outer("outer");
    outer.add(FilterFactory::create({"brighten", 10}));
    outer.add(std::move(inner));
    t.check("nested pipeline name", outer.name(),
            std::string("outer[brighten(10) -> inner[invert]]"));

    Grid g(1, 1, Color(0, 0, 0));
    outer.apply(g);   // brighten 10 -> (10,10,10), invert -> (245,245,245)
    t.check("nested pipeline applies in order", g(0, 0), Color(245, 245, 245));
}

void yours(TestReport& t) {
    // ---- Matrix with other element types ----
    Matrix<double> md(2, 2, {0.5, 1.5,
                             2.5, 3.5});
    t.checkNear("Matrix<double> at(1, 0)", md.at(1, 0), 2.5);
    t.check("Matrix<double> copies are equal", Matrix<double>(md), md);

    Matrix<Color> mc(2, 2, Color(10, 20, 30));
    t.check("Matrix<Color> fill value", mc.at(1, 1), Color(10, 20, 30));
    mc.at(0, 1) = Color(1, 2, 3);
    t.check("Matrix<Color> != after a change", mc != Matrix<Color>(2, 2, Color(10, 20, 30)), true);

    Matrix<int> none;
    t.check("empty Matrix is empty", none.empty(), true);
    t.check("empty Matrix has 0 rows", none.rows(), 0);
    t.checkThrows<std::out_of_range>("Matrix negative index throws",
                                     [] { Matrix<int>(2, 2).at(-1, 0); });
    t.checkThrows<std::invalid_argument>("Matrix negative size throws",
                                         [] { Matrix<int>(-1, 3); });

    std::ostringstream printed;
    printed << Matrix<int>(2, 2, {1, 2, 3, 4});
    t.check("Matrix operator<<", printed.str(), std::string("[1, 2]\n[3, 4]"));

    // ---- Color operators ----
    t.check("Color + Color clamps high", Color(200, 100, 0) + Color(100, 100, 5), Color(255, 200, 5));
    t.check("Color - Color clamps low", Color(10, 50, 100) - Color(20, 20, 20), Color(0, 30, 80));
    t.check("Color + negative int clamps low", Color(5, 50, 255) + (-10), Color(0, 40, 245));
    t.check("double * Color", 0.5 * Color(200, 100, 51), Color(100, 50, 26));
    t.check("Color * 2 clamps high", Color(100, 200, 0) * 2.0, Color(200, 255, 0));
    t.check("Color gray", Color::gray(77), Color(77, 77, 77));
    t.check("Color fromHex without #", Color::fromHex("00ff10"), Color(0, 255, 16));
    t.checkThrows<std::invalid_argument>("Color fromHex non-hex throws",
                                         [] { Color::fromHex("#zz0000"); });
    t.checkThrows<std::out_of_range>("Color operator[3] throws", [] { Color(1, 2, 3)[3]; });
    t.check("luminance of a gray is that gray", Color(254, 254, 254).luminance(), 254);
    t.check("Color == and !=", Color(1, 2, 3) == Color(1, 2, 3) && Color(1, 2, 3) != Color(3, 2, 1), true);

    std::ostringstream colorText;
    colorText << Color(255, 128, 0);
    t.check("Color operator<<", colorText.str(), std::string("rgb(255, 128, 0)"));

    // ---- Kernels ----
    t.checkNear("boxBlur sums to 1", Kernel::boxBlur().sum(), 1.0);
    t.checkNear("gaussianBlur sums to 1", Kernel::gaussianBlur().sum(), 1.0);
    t.checkNear("emboss sums to 1", Kernel::emboss().sum(), 1.0);
    t.checkThrows<std::invalid_argument>("3x5 kernel throws",
                                         [] { Kernel(Matrix<double>(3, 5)); });

    // ---- Filters on a tiny hand-built grid ----
    Grid tiny(1, 3, {Color(255, 0, 0), Color(0, 255, 0), Color(0, 0, 255)});
    Grid flipped = tiny;
    FilterFactory::create({"flipH", 0})->apply(flipped);
    t.check("flipH on 1x3", flipped, Grid(1, 3, {Color(0, 0, 255), Color(0, 255, 0), Color(255, 0, 0)}));

    Grid turned = tiny;
    FilterFactory::create({"rotate", 90})->apply(turned);
    t.check("rotate 90 makes 1x3 into 3x1", turned.rows() == 3 && turned.cols() == 1, true);
    t.check("rotate 90 puts the first pixel on top", turned(0, 0), Color(255, 0, 0));

    Grid gray(1, 1, Color(255, 0, 0));
    FilterFactory::create({"grayscale", 0})->apply(gray);
    t.check("grayscale of pure red", gray(0, 0), Color(76, 76, 76));

    Grid center(3, 3, Color(10, 10, 10));
    center(1, 1) = Color(100, 100, 100);
    FilterFactory::create({"edgeDetect", 0})->apply(center);
    t.check("edgeDetect brightens a lone bright pixel", center(1, 1), Color(255, 255, 255));

    // ---- Factory and presets ----
    t.check("sketch preset name", FilterFactory::create({"sketch", 0})->name(),
            std::string("sketch[grayscale -> edgeDetect -> invert]"));
    t.checkThrows<std::invalid_argument>("unknown preset throws",
                                         [] { FilterFactory::create({"nope", 0}); });
}

}  // namespace

bool runAllTests() {
    TestReport t;
    provided(t);
    yours(t);
    return t.summary();
}
