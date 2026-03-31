#pragma once
#include <vector>
#include <string>
#include <utility>

namespace Constants {

inline const std::vector<std::pair<std::string, int>> INTERVALS = {
    {"Unison (0)",      0},
    {"Minor 2nd (1)",   1},
    {"Major 2nd (2)",   2},
    {"Minor 3rd (3)",   3},
    {"Major 3rd (4)",   4},
    {"Fourth (5)",      5},
    {"Tritone (6)",     6},
    {"Fifth (7)",       7},
    {"Minor 6th (8)",   8},
    {"Major 6th (9)",   9},
    {"Minor 7th (10)", 10},
    {"Major 7th (11)", 11},
    {"Octave (12)",    12},
};

} // namespace Constants
