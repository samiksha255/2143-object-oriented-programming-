# P02 - Image Tool, Part 1: Args and Image

This is the first part of `imgtool`, a small image editor you run from the terminal. Right now it reads the command line, opens a picture, can make it black and white, and writes the result to a new file.

## My files

- **src/Args.cpp** handles everything typed after the program name. It works with long names, short letters, the `=` style, minus signs and repeats, and keeps them in the same order. When something is wrong, the user sees exactly which word caused the problem.
- **src/Image.cpp** holds the picture class. Loading hands the memory from stb to a smart pointer, so it gets released automatically, even when something fails halfway. Problems are reported by throwing, and `main.cpp` decides what to show.
- **src/Platform.cpp** launches the finished file in whatever viewer Windows, macOS or Linux uses by default.

## Things I learned

- Making the `Args` constructor private means nobody can create a half-checked object. You can only get one through `parse`, so it's always valid.
- Width and height aren't saved anywhere. They come straight from the grid, which means they stay correct later when P03 rotates things.
- A token like `-20` is a number, not a flag, because a dash followed by a digit counts as negative.
- `std::stoi` quietly accepts `20abc` as 20, so I also compare how many characters it used.
- On Windows or Linux, a few grayscale pixels can be 1 shade away from `HuldaBW.png`. That reference was made on an Apple Silicon Mac, where the compiler fuses the multiply and add steps, so rounding differs slightly.

## Testing

I compared my grayscale output against HuldaBW.png with a short Python script (Pillow), tried every row of the error table, confirmed each one exits with status 1, and did a fresh rebuild to make sure there are no warnings. Saving to .jpg and .bmp also works.

## Build and Run

```bash
cmake -S . -B build        # on Windows MSYS2 add: -G Ninja
cmake --build build
./build/imgtool <input_image> <output_image> [options]
```

## Example Commands

```bash
# 1. Grayscale
./build/imgtool images/Hulda.jpg out.png -g

# 2. Several options, mixing long, short and = forms, then open the result
./build/imgtool images/Hulda.png out.png --brighten=20 -g -r 90 -b -5 --open

# 3. Save as JPG
./build/imgtool images/Hulda.png out.jpg --grayscale

# 4. Error: brighten value too big
./build/imgtool images/Hulda.png out.png -b 300

# 5. Error: input file doesn't exist
./build/imgtool images/nope.png out.png
```
