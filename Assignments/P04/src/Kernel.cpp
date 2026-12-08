// Kernel.cpp - convolution weights and the named kernels.

#include "Kernel.h"

#include <stdexcept>
#include <utility>

// A kernel needs a center cell, so it must be square with an odd side of 3 or more.
Kernel::Kernel(Matrix<double> weights) : weights_(std::move(weights)) {
    const int n = weights_.rows();
    if (n != weights_.cols() || n < 3 || n % 2 == 0)
        throw std::invalid_argument("kernel must be square with an odd size of at least 3, got "
                                    + std::to_string(weights_.rows()) + " x "
                                    + std::to_string(weights_.cols()));
}

int Kernel::size() const { return weights_.rows(); }

double Kernel::operator()(int r, int c) const { return weights_(r, c); }

double Kernel::sum() const {
    double total = 0.0;
    for (double w : weights_)
        total += w;
    return total;
}

// ---- Named kernels ----

Kernel Kernel::identity() {
    return Kernel(Matrix<double>(3, 3, {0, 0, 0,
                                        0, 1, 0,
                                        0, 0, 0}));
}

Kernel Kernel::boxBlur() {
    return Kernel(Matrix<double>(3, 3, 1.0 / 9.0));   // every weight 1/9
}

Kernel Kernel::gaussianBlur() {
    Matrix<double> w(3, 3, {1, 2, 1,
                            2, 4, 2,
                            1, 2, 1});
    w.forEach([](double& x) { x /= 16.0; });
    return Kernel(w);
}

Kernel Kernel::sharpen() {
    return Kernel(Matrix<double>(3, 3, { 0, -1,  0,
                                        -1,  5, -1,
                                         0, -1,  0}));
}

Kernel Kernel::edgeDetect() {
    return Kernel(Matrix<double>(3, 3, {-1, -1, -1,
                                        -1,  8, -1,
                                        -1, -1, -1}));
}

Kernel Kernel::emboss() {
    return Kernel(Matrix<double>(3, 3, {-2, -1, 0,
                                        -1,  1, 1,
                                         0,  1, 2}));
}

std::ostream& operator<<(std::ostream& os, const Kernel& k) {
    return os << k.weights_;
}
