#pragma once
#include <vector>
#include <string>
#include <map>

namespace Constants {

using Chord       = std::vector<int>;
using Progression = std::vector<Chord>;

inline const std::map<std::string, Progression> CHORD_PROGRESSIONS = {
    { "IV - V - iii - vi",      {{5,9,12},{7,11,14},{4,7,11},{9,12,16}} },
    { "I - IV - V - I",         {{0,4,7},{5,9,12},{7,11,14},{0,4,7,12}} },
    { "I - V - vi - IV (Pop)",  {{0,4,7},{7,11,14},{9,12,16},{5,9,12}} },
    { "I - vi - IV - V",        {{0,4,7},{9,12,16},{5,9,12},{7,11,14}} },
    { "Royal Road",             {{0,4,7},{7,11,14},{9,12,16},{4,7,11},{5,9,12},{0,4,7},{5,9,12},{7,11,14}} },
    { "ii - V - I (Jazz)",      {{2,5,9},{7,11,14},{0,4,7,12}} },
    { "ii - V - I - VI (Jazz)", {{2,5,9},{7,11,14},{0,4,7,12},{9,13,16}} },
    { "I - IV - ii - V",        {{0,4,7},{5,9,12},{2,5,9},{7,11,14}} },
    { "Pachelbel Canon",        {{0,4,7},{7,11,14},{9,12,16},{4,7,11},{5,9,12},{0,4,7},{5,9,12},{7,11,14}} },
    { "Circle of Fifths (4)",   {{0,4,7},{5,9,12},{10,14,17},{3,7,10}} },
    { "i - iv - V - i (Minor)", {{0,3,7},{5,8,12},{7,11,14},{0,3,7,12}} },
    { "i - VI - III - VII",     {{0,3,7},{8,12,15},{3,7,10},{10,14,17}} },
    { "i - VII - VI - VII",     {{0,3,7},{10,14,17},{8,12,15},{10,14,17}} },
    { "Andalusian Cadence",     {{0,4,7},{-1,3,7},{-3,0,5},{-5,-1,2}} },
    { "I - bVII - IV (Rock)",   {{0,4,7},{-2,2,5},{5,9,12}} },
    { "I - bVI - bVII - I",     {{0,4,7},{8,12,15},{10,14,17},{0,4,7,12}} },
    { "12-Bar Blues",           {{0,4,7},{0,4,7},{0,4,7},{0,4,7},{5,9,12},{5,9,12},
                                  {0,4,7},{0,4,7},{7,11,14},{5,9,12},{0,4,7},{7,11,14}} },
};

inline const std::vector<std::string> PROGRESSION_NAMES = {
    "IV - V - iii - vi", "I - IV - V - I", "I - V - vi - IV (Pop)",
    "I - vi - IV - V", "Royal Road", "ii - V - I (Jazz)",
    "ii - V - I - VI (Jazz)", "I - IV - ii - V", "Pachelbel Canon",
    "Circle of Fifths (4)", "i - iv - V - i (Minor)", "i - VI - III - VII",
    "i - VII - VI - VII", "Andalusian Cadence", "I - bVII - IV (Rock)",
    "I - bVI - bVII - I", "12-Bar Blues"
};

inline const std::vector<std::pair<std::string, int>> CHORD_SPEEDS = {
    {"Very Slow", 3200}, {"Slow", 2000}, {"Medium", 1200},
    {"Fast", 700}, {"Very Fast", 400}
};

} // namespace Constants
