// Args.cpp - Args::parse and Args::print.

#include "Args.h"
#include "Console.h"   // printError, printUsage

#include <algorithm>   // std::transform
#include <cctype>      // std::isdigit, std::tolower
#include <cstdlib>     // std::exit
#include <iostream>
#include <stdexcept>   // std::invalid_argument, std::out_of_range
#include <string>
#include <utility>     // std::pair
#include <vector>

// -----------------------------------------------------------------------
// Helper functions, private to this file.
// -----------------------------------------------------------------------
namespace {

// Prints a colored error and the usage line, then exits.
[[noreturn]] void fail(const std::string& msg) {
    printError(msg);
    printUsage();
    std::exit(1);
}

// True if the name ends in .png, .jpg, .jpeg or .bmp (any capitalization).
bool isImageFile(const std::string& filename) {
    size_t dot = filename.find_last_of('.');
    if (dot == std::string::npos)
        return false;

    std::string ext = filename.substr(dot);
    std::transform(ext.begin(), ext.end(), ext.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });

    return ext == ".png" || ext == ".jpg" || ext == ".jpeg" || ext == ".bmp";
}

// "--brighten=20" -> ("--brighten", "20").  "-g" -> ("-g", "").
std::pair<std::string, std::string> splitEq(const std::string& token) {
    size_t eq = token.find('=');
    if (eq == std::string::npos)
        return {token, ""};
    return {token.substr(0, eq), token.substr(eq + 1)};
}

// "-g" and "--blur" are options. "-20" is a negative number, not an option.
bool looksLikeOption(const std::string& s) {
    return s.size() >= 2 && s[0] == '-'
        && !std::isdigit(static_cast<unsigned char>(s[1]));
}

// Turns a flag the user typed into the operation name, or "" if unknown.
std::string operationName(const std::string& flag) {
    if (flag == "--grayscale" || flag == "-g") return "grayscale";
    if (flag == "--blur"      || flag == "-l") return "blur";
    if (flag == "--flipH"     || flag == "-h") return "flipH";
    if (flag == "--flipV"     || flag == "-v") return "flipV";
    if (flag == "--invert"    || flag == "-i") return "invert";
    if (flag == "--brighten"  || flag == "-b") return "brighten";
    if (flag == "--rotate"    || flag == "-r") return "rotate";
    if (flag == "--open")                      return "open";
    return "";
}

// Gets the value for a valued option: either the part after '=',
// or the next token (and then moves i forward past it).
std::string takeValue(const std::string& flag, bool hasEq, const std::string& inlineValue,
                      const std::vector<std::string>& tokens, size_t& i) {
    if (hasEq) {
        if (inlineValue.empty())
            fail("'" + flag + "' requires an integer value");
        return inlineValue;
    }

    if (i + 1 >= tokens.size())
        fail("'" + flag + "' requires an integer value");

    const std::string& next = tokens[i + 1];
    if (looksLikeOption(next))
        fail("'" + flag + "' expected a value but got option '" + next + "'");

    ++i;   // the value token is used up
    return next;
}

// Converts text to a whole int, or fails. "20abc" and "twenty" both fail.
int toInt(const std::string& flag, const std::string& text) {
    size_t used = 0;
    int value = 0;
    try {
        value = std::stoi(text, &used);
    } catch (const std::invalid_argument&) {
        fail("invalid integer for '" + flag + "': '" + text + "'");
    } catch (const std::out_of_range&) {
        fail("invalid integer for '" + flag + "': '" + text + "'");
    }

    // stoi("20abc") returns 20 and stops early, so check it read everything.
    if (used != text.size())
        fail("invalid integer for '" + flag + "': '" + text + "'");

    return value;
}

}  // namespace

// -----------------------------------------------------------------------
// Args::parse
// -----------------------------------------------------------------------
Args Args::parse(int argc, char* argv[]) {
    Args args;

    // Copy argv[1..argc-1] into strings, so we never index argv directly.
    std::vector<std::string> tokens(argv + 1, argv + argc);

    // The two required positional arguments.
    if (tokens.empty())
        fail("input and output files are required");
    if (tokens.size() == 1)
        fail("output file is required");

    args.input = tokens[0];
    args.output = tokens[1];

    if (!isImageFile(args.input))
        fail("input must be an image file (.png, .jpg, .jpeg, .bmp): '" + args.input + "'");
    if (!isImageFile(args.output))
        fail("output must be an image file (.png, .jpg, .jpeg, .bmp): '" + args.output + "'");

    // Everything after the two file names is an option.
    for (size_t i = 2; i < tokens.size(); ++i) {
        const std::string& token = tokens[i];

        if (!looksLikeOption(token))
            fail("unexpected argument '" + token + "'");

        auto [flag, inlineValue] = splitEq(token);
        bool hasEq = token.find('=') != std::string::npos;
        std::string name = operationName(flag);

        if (name.empty())
            fail("unknown option '" + flag + "'");

        if (name == "brighten" || name == "rotate") {
            int value = toInt(flag, takeValue(flag, hasEq, inlineValue, tokens, i));

            if (name == "brighten" && (value < -255 || value > 255))
                fail("'" + flag + "' must be in [-255, 255]");
            if (name == "rotate" && value != 0 && value != 90 && value != 180 && value != 270)
                fail("'" + flag + "' must be one of {0, 90, 180, 270}");

            args.order.push_back({name, value});
        } else {
            // Flags like -g and --open don't take a value.
            if (hasEq)
                fail("'" + flag + "' does not take a value");

            if (name == "open")
                args.open = true;
            else
                args.order.push_back({name, 0});
        }
    }

    return args;
}

// -----------------------------------------------------------------------
// Args::print
// -----------------------------------------------------------------------
void Args::print() const {
    std::cout << "INPUT   : " << input << "\n";
    std::cout << "OUTPUT  : " << output << "\n";

    std::cout << "ORDER   :";
    for (const Operation& op : order)
        std::cout << " " << op.label();
    std::cout << "\n";
}
