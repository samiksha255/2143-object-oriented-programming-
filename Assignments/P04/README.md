# P04 - Image Tool, Part 3: Templates, Color and Kernels

This is the last part of `imgtool`. The picture is now stored in my own `Matrix<Color>` template, colours can never go outside 0 to 255, and one convolution loop gives me sharpen, edge detect, emboss and two kinds of blur just by swapping a small grid of numbers.

## My files

- **Matrix.h** is a class template: one flat vector with a row count and column count. I wrote the list constructor, bounds checking, `forEach` (a template inside a template, so it has two template lines), `==`, `!=` and printing one row per line.
- **Color.cpp** finishes the colour class. Every operator builds its answer through the constructor that clamps, so nothing can sneak past 255 or below 0. `fromHex`, `gray`, `luminance` and `operator[]` are in here too.
- **Kernel.cpp** checks that a kernel is square with an odd side of 3 or more, adds up the weights, and has the six named kernels.
- **Pipeline.cpp** now inherits from `Filter`, so a whole pipeline can sit inside another one. Its `name()` shows the children inside brackets.
- **Grayscale, FlipH, FlipV, Rotate, Invert** are my P03 filters moved over to `Matrix<Color>`. Grayscale and Invert became a single `forEach` line each. FlipV had to swap pixel by pixel because a Matrix has no row vectors any more.
- **FilterFactory.cpp** has the `preset` helper. Its lambda copies the label and steps by value because it runs long after `preset()` returns.
- **Tests.cpp** has 32 tests of my own on top of the 17 provided ones (49 in total, all passing).

## My preset: vintage

`--preset vintage` runs gaussian blur, then grayscale, then brighten by 25, then sharpen. The blur and the extra brightness give the soft, washed-out look of an old print, and the sharpen at the end brings back just enough of the outlines so it doesn't look out of focus.

## Things I learned

- Templates have to live in the header, because the compiler writes `Matrix<Color>` and `Matrix<double>` wherever they get used and needs the full code there.
- Because `Color` clamps right away, `-b 100 -b -100` doesn't come back to the start any more. That's the trade for never having a broken colour.
- `KernelFilter` adds up the weighted sum in `double` first and makes one `Color` at the end. Using the clamping operators step by step would chop off the negative weights of sharpen halfway through.
- My grayscale now rounds instead of cutting off the decimals (that's what `luminance()` asks for), so it can be 1 shade off from P02's `HuldaBW.png`.

## Build and Run

```bash
cmake -S . -B build        # on Windows MSYS2 add: -G Ninja
cmake --build build
./build/imgtool <input_image> <output_image> [options]
./build/imgtool --test
```

## Example Commands

```bash
# 1. Two kernels: sharpen then emboss
./build/imgtool images/my_82_jeep.png out1.jpg --sharpen --emboss

# 2. Kernel: edge detection on its own
./build/imgtool images/Hulda.png out2.png --edgeDetect

# 3. My own preset
./build/imgtool images/my_82_jeep.png out3.png --preset vintage

# 4. A preset in the middle of other filters
./build/imgtool images/Hulda.png out4.png -b 20 --preset sketch -r 90

# 5. Error: a preset that doesn't exist
./build/imgtool images/Hulda.png out5.png --preset nope
```

## Output of `--test`

```text
PASS Matrix rows
PASS Matrix cols
PASS Matrix at(1, 2)
PASS Matrix at(2, 0) throws
PASS Matrix wrong value count throws
PASS Matrix forEach doubles
PASS Color clamps in constructor
PASS Color + int clamps
PASS Color * 0.5
PASS Color fromHex
PASS Color fromHex bad input throws
PASS Color operator[] green
PASS sharpen sums to 1 (within 0.000000)
PASS edgeDetect sums to 0 (within 0.000000)
PASS 2x2 kernel throws
PASS nested pipeline name
PASS nested pipeline applies in order
PASS Matrix<double> at(1, 0) (within 0.000000)
PASS Matrix<double> copies are equal
PASS Matrix<Color> fill value
PASS Matrix<Color> != after a change
PASS empty Matrix is empty
PASS empty Matrix has 0 rows
PASS Matrix negative index throws
PASS Matrix negative size throws
PASS Matrix operator<<
PASS Color + Color clamps high
PASS Color - Color clamps low
PASS Color + negative int clamps low
PASS double * Color
PASS Color * 2 clamps high
PASS Color gray
PASS Color fromHex without #
PASS Color fromHex non-hex throws
PASS Color operator[3] throws
PASS luminance of a gray is that gray
PASS Color == and !=
PASS Color operator<<
PASS boxBlur sums to 1 (within 0.000000)
PASS gaussianBlur sums to 1 (within 0.000000)
PASS emboss sums to 1 (within 0.000000)
PASS 3x5 kernel throws
PASS flipH on 1x3
PASS rotate 90 makes 1x3 into 3x1
PASS rotate 90 puts the first pixel on top
PASS grayscale of pure red
PASS edgeDetect brightens a lone bright pixel
PASS sketch preset name
PASS unknown preset throws
ALL PASS: 49 passed, 0 failed
```
