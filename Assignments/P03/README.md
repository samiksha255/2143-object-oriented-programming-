# P03 - Image Tool, Part 2: The Filter Pipeline

In P02 my program could only make a picture black and white. Now each edit is its own class, and a pipeline runs them one after another in whatever order I type them.

## My files

- **Pipeline.cpp** keeps the filters in a vector of smart pointers, adds new ones by moving them in, skips nulls, runs every one in order and prints the chain of steps.
- **Grayscale.cpp** is my old P02 grayscale loop, moved into its own class.
- **FlipH.cpp / FlipV.cpp** mirror sideways or upside down. They only go up to the middle, otherwise the second half would undo the first.
- **Rotate.cpp** turns clockwise into a fresh grid. For 90 and 270 the new grid has the width and height swapped. The constructor refuses any angle that isn't 0, 90, 180 or 270.
- **Invert.h / Invert.cpp** are written from nothing: each colour value becomes 255 minus itself, which gives a negative.
- **FilterFactory.cpp** maps every name to a lambda that builds that filter, and throws when a name isn't known.
- **Args.cpp** is my P02 parser with one new line so `--invert` / `-i` works.

## Things I learned

- A `vector<Filter>` wouldn't work, since `Filter` is abstract and a derived object would get sliced. Pointers to the base class fix that, and `unique_ptr` deletes them for me, so `Pipeline` needs no destructor.
- Because `apply` is virtual, the pipeline never has to know which kind of filter it's holding.
- To add Invert I only touched its own files, one factory line and one parser line. `main.cpp`, `Pipeline` and `Image` stayed the same, which is what open/closed means.

## Testing

I checked the identities with `cmp`: four 90 turns, two horizontal flips, two inverts and two vertical flips all give back the original exactly. A 180 turn equals `-h -v`, and 90 followed by 180 equals 270. I also tried a tiny 5 by 3 picture to make sure odd sizes have no off by one errors.

## Build and Run

```bash
cmake -S . -B build        # on Windows MSYS2 add: -G Ninja
cmake --build build
./build/imgtool <input_image> <output_image> [options]
```

## Example Commands

```bash
# 1. Rotate, grayscale, darken, then negative
./build/imgtool images/Hulda.png out1.png -r 90 -g -b=-30 -i

# 2. Brighten first, then invert
./build/imgtool images/Hulda.png out2.png -b 80 -i

# 3. Same two filters, opposite order: invert first, then brighten
./build/imgtool images/Hulda.png out3.png -i -b 80

# 4. Mirror and blur
./build/imgtool images/Hulda.png out4.png --flipH --blur

# 5. Error: rotate only takes 0, 90, 180 or 270
./build/imgtool images/Hulda.png out5.png -r 45
```

Commands 2 and 3 look different because brightening first pushes the light areas past white, so they turn almost black after inverting. Inverting first turns them dark, and then the extra 80 lifts every pixel, so the whole negative comes out lighter.
