// Image.cpp - every Image member function.

#include "Image.h"

#include "stb_image.h"         // declarations only; bodies are in stb_impl.cpp
#include "stb_image_write.h"

#include <algorithm>   // std::clamp, std::transform
#include <cctype>      // std::tolower
#include <memory>      // std::unique_ptr
#include <stdexcept>   // std::invalid_argument, std::out_of_range, std::runtime_error
#include <string>
#include <vector>

namespace {

// Throws if (row, col) is not inside a w x h image. Used by both at() functions.
void checkBounds(int row, int col, int w, int h) {
    if (row < 0 || row >= h || col < 0 || col >= w)
        throw std::out_of_range("pixel (" + std::to_string(row) + ", " + std::to_string(col)
                                + ") is outside Image(" + std::to_string(w) + " x "
                                + std::to_string(h) + ")");
}

}  // namespace

// Makes a black image with 'height' rows and 'width' columns.
Image::Image(int width, int height) {
    if (width < 1 || height < 1)
        throw std::invalid_argument("image size must be at least 1 x 1, got "
                                    + std::to_string(width) + " x " + std::to_string(height));

    pixels_.assign(static_cast<size_t>(height),
                   std::vector<Pixel>(static_cast<size_t>(width)));
}

// Static factory: reads the file with stb_image and copies it into an Image.
Image Image::load(const std::string& filename) {
    int w = 0, h = 0, channelsInFile = 0;

    // RAII: unique_ptr owns the C buffer and calls stbi_image_free on it
    // when 'data' goes out of scope, even if we throw below.
    std::unique_ptr<unsigned char, decltype(&stbi_image_free)> data(
        stbi_load(filename.c_str(), &w, &h, &channelsInFile, 3),   // 3 = force RGB
        &stbi_image_free);

    if (!data)
        throw std::runtime_error("cannot read image '" + filename + "'");

    Image img(w, h);
    const unsigned char* bytes = data.get();

    for (int row = 0; row < h; ++row) {
        for (int col = 0; col < w; ++col) {
            int i = (row * w + col) * 3;   // first byte of this pixel
            Pixel& p = img.at(row, col);
            p.r = bytes[i];
            p.g = bytes[i + 1];
            p.b = bytes[i + 2];
        }
    }
    return img;
}

// Writes the image. The file extension decides the format.
void Image::save(const std::string& filename, int jpegQuality) const {
    int w = width();
    int h = height();

    // Flatten the grid into r, g, b, r, g, b, ... and clamp to [0, 255].
    std::vector<unsigned char> data;
    data.reserve(static_cast<size_t>(w) * static_cast<size_t>(h) * 3);
    for (const auto& row : pixels_) {
        for (const Pixel& p : row) {
            data.push_back(static_cast<unsigned char>(std::clamp(p.r, 0, 255)));
            data.push_back(static_cast<unsigned char>(std::clamp(p.g, 0, 255)));
            data.push_back(static_cast<unsigned char>(std::clamp(p.b, 0, 255)));
        }
    }

    // Lowercase extension, for example ".JPG" becomes ".jpg".
    std::string ext;
    size_t dot = filename.find_last_of('.');
    if (dot != std::string::npos)
        ext = filename.substr(dot);
    std::transform(ext.begin(), ext.end(), ext.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });

    int ok = 0;
    if (ext == ".jpg" || ext == ".jpeg")
        ok = stbi_write_jpg(filename.c_str(), w, h, 3, data.data(), jpegQuality);
    else if (ext == ".bmp")
        ok = stbi_write_bmp(filename.c_str(), w, h, 3, data.data());
    else
        ok = stbi_write_png(filename.c_str(), w, h, 3, data.data(), w * 3);

    if (ok == 0)
        throw std::runtime_error("cannot write image '" + filename + "'");
}

// Number of columns. An empty grid has no first row, so check that first.
int Image::width() const {
    if (pixels_.empty())
        return 0;
    return static_cast<int>(pixels_[0].size());
}

// Number of rows.
int Image::height() const {
    return static_cast<int>(pixels_.size());
}

Pixel& Image::at(int row, int col) {
    checkBounds(row, col, width(), height());
    return pixels_[static_cast<size_t>(row)][static_cast<size_t>(col)];
}

const Pixel& Image::at(int row, int col) const {
    checkBounds(row, col, width(), height());
    return pixels_[static_cast<size_t>(row)][static_cast<size_t>(col)];
}

Grid& Image::pixels() { return pixels_; }
const Grid& Image::pixels() const { return pixels_; }

// Luminance formula: green counts the most because our eyes see it best.
void Image::toGrayscale() {
    for (auto& row : pixels_) {
        for (Pixel& p : row) {
            int gray = static_cast<int>(0.299 * p.r + 0.587 * p.g + 0.114 * p.b);
            p.r = gray;
            p.g = gray;
            p.b = gray;
        }
    }
}

// Prints: Image(546 x 640)
std::ostream& operator<<(std::ostream& os, const Image& img) {
    return os << "Image(" << img.width() << " x " << img.height() << ")";
}
