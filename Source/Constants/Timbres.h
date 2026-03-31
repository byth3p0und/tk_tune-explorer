#pragma once
#include <vector>
#include <string>
#include <map>
#include <utility>

namespace Constants {

using Partial        = std::pair<int, float>;
using TimbrePartials = std::vector<Partial>;

inline const std::map<std::string, TimbrePartials> TIMBRES = {
    { "Sine",        {{1, 1.00f}} },
    { "Flute",       {{1, 0.85f}, {2, 0.20f}, {3, 0.04f}} },
    { "Recorder",    {{1, 0.80f}, {2, 0.30f}, {3, 0.12f}, {4, 0.04f}} },
    { "Organ",       {{1, 0.70f}, {2, 0.50f}, {3, 0.30f}, {4, 0.15f}, {5, 0.08f}, {6, 0.04f}} },
    { "Harmonium",   {{1, 0.65f}, {2, 0.55f}, {3, 0.40f}, {4, 0.25f}, {5, 0.15f}, {6, 0.08f}, {7, 0.04f}} },
    { "Strings",     {{1, 0.60f}, {2, 0.40f}, {3, 0.25f}, {4, 0.18f}, {5, 0.12f}, {6, 0.08f}, {7, 0.05f}} },
    { "Cello",       {{1, 0.70f}, {2, 0.50f}, {3, 0.35f}, {4, 0.20f}, {5, 0.10f}, {6, 0.05f}} },
    { "Brass",       {{1, 0.50f}, {2, 0.60f}, {3, 0.50f}, {4, 0.30f}, {5, 0.20f}, {6, 0.12f}, {7, 0.07f}} },
    { "Trumpet",     {{1, 0.40f}, {2, 0.65f}, {3, 0.55f}, {4, 0.40f}, {5, 0.25f}, {6, 0.15f}, {7, 0.08f}, {8, 0.04f}} },
    { "Oboe",        {{1, 0.60f}, {2, 0.55f}, {3, 0.45f}, {4, 0.30f}, {5, 0.20f}, {6, 0.12f}, {7, 0.06f}, {8, 0.03f}} },
    { "Clarinet",    {{1, 0.80f}, {3, 0.50f}, {5, 0.25f}, {7, 0.10f}, {9, 0.04f}} },
    { "Piano",       {{1, 1.00f}, {2, 0.50f}, {3, 0.25f}, {4, 0.12f}, {5, 0.06f}, {6, 0.03f}, {7, 0.015f}} },
    { "Harpsichord", {{1, 0.90f}, {2, 0.60f}, {3, 0.35f}, {4, 0.20f}, {5, 0.10f}, {6, 0.05f}, {7, 0.025f}, {8, 0.01f}} },
};

inline const std::vector<std::string> TIMBRE_NAMES = {
    "Sine", "Flute", "Recorder", "Organ", "Harmonium",
    "Strings", "Cello", "Brass", "Trumpet", "Oboe",
    "Clarinet", "Piano", "Harpsichord"
};

} // namespace Constants
