#pragma once
#include <array>
#include <map>
#include <string>
#include <vector>
#include <cmath>

namespace Constants {

using Ratios = std::array<double, 12>;

inline const std::map<std::string, Ratios> TEMPERAMENTS = {
    { "Equal", {
        1.0, std::pow(2.0,1.0/12), std::pow(2.0,2.0/12), std::pow(2.0,3.0/12),
        std::pow(2.0,4.0/12), std::pow(2.0,5.0/12), std::pow(2.0,6.0/12),
        std::pow(2.0,7.0/12), std::pow(2.0,8.0/12), std::pow(2.0,9.0/12),
        std::pow(2.0,10.0/12), std::pow(2.0,11.0/12)
    }},
    { "Just", {
        1.0, 16.0/15, 9.0/8, 6.0/5, 5.0/4, 4.0/3,
        45.0/32, 3.0/2, 8.0/5, 5.0/3, 9.0/5, 15.0/8
    }},
    { "Pythagorean", {
        1.0, 256.0/243, 9.0/8, 32.0/27, 81.0/64, 4.0/3,
        729.0/512, 3.0/2, 128.0/81, 27.0/16, 16.0/9, 243.0/128
    }},
    { "Meantone", {
        1.0, 1.06998, 1.11803, 1.19627, 1.25, 1.33748,
        1.39754, 1.49535, 1.6, 1.67185, 1.78885, 1.86919
    }},
    { "Werckmeister", {
        1.0, 1.05350, 1.11803, 1.18519, 1.25237, 1.33333,
        1.40466, 1.49492, 1.58019, 1.67029, 1.77778, 1.87755
    }},
    { "Kirnberger III", {
        1.0, 1.05350, 1.12500, 1.18920, 1.25000, 1.33333,
        1.40625, 1.50000, 1.58740, 1.66667, 1.77778, 1.87500
    }},
    { "Vallotti", {
        1.0, 1.05647, 1.12500, 1.18921, 1.25198, 1.33426,
        1.40671, 1.49831, 1.58740, 1.67540, 1.78180, 1.87500
    }},
};

inline const std::vector<std::string> TEMPERAMENT_NAMES = {
    "Equal", "Just", "Pythagorean", "Meantone",
    "Werckmeister", "Kirnberger III", "Vallotti"
};

inline const std::vector<std::string> NOTE_NAMES = {
    "C","C#","D","D#","E","F","F#","G","G#","A","A#","B"
};

inline const std::vector<std::pair<std::string, double>> REF_PRESETS = {
    {"A=415", 415.0}, {"A=432", 432.0}, {"A=440", 440.0},
    {"A=443", 443.0}, {"A=466", 466.0}
};

} // namespace Constants
