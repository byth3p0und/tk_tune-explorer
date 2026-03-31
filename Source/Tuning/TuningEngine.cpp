#include "TuningEngine.h"
#include <cmath>
#include <stdexcept>
#include <algorithm>
#include <limits>

namespace Tuning {

TuningEngine::TuningEngine() { setTemperament("Equal"); }

void TuningEngine::setTemperament(const std::string& name) {
    auto it = Constants::TEMPERAMENTS.find(name);
    if (it == Constants::TEMPERAMENTS.end())
        throw std::invalid_argument("Unknown temperament: " + name);
    temperamentName = name;
    ratios = it->second;
}

void TuningEngine::setRefPitch(double hz) { refPitch = hz; }
void TuningEngine::setStretch (double s)  { stretch  = s;  }

double TuningEngine::calcRawB(int midi) const {
    if (stretch == 0.0) return 0.0;
    const double d = (midi - 60) / 36.0;
    return 0.00015 * (1.0 + 8.0 * d * d) * (stretch / 3.0);
}

double TuningEngine::calcFund(int midi) const {
    const int s   = midi - 60;
    const int oct = (int)std::floor((double)s / 12.0);
    const int pc  = ((s % 12) + 12) % 12;
    const double c4   = refPitch / ratios[9];
    const double base = c4 * ratios[pc] * std::pow(2.0, (double)oct);
    if (stretch == 0.0) return base;
    const double B = calcRawB(midi);
    const double deltaCents = 100.0 * B * std::pow(2.0, std::abs((double)oct))
                              * (oct > 0 ? 1.0 : oct < 0 ? -1.0 : 0.0);
    return base * std::pow(2.0, deltaCents / 1200.0);
}

double TuningEngine::partialF(double fund, int n, double B) {
    if (B <= 0.0) return fund * n;
    return fund * n * std::sqrt(1.0 + B * n * n);
}

BeatResult TuningEngine::computeBeat(double f1, double f2) {
    double minBeat = std::numeric_limits<double>::infinity();
    int bn = 1, bm = 1;
    for (int n = 1; n <= 8; ++n)
        for (int m = 1; m <= 8; ++m) {
            const double b = std::abs(f1 * n - f2 * m);
            if (b < minBeat) { minBeat = b; bn = n; bm = m; }
        }
    return { minBeat, bn, bm };
}

double TuningEngine::centsFromEqual(int midi) const {
    const auto& eq = Constants::TEMPERAMENTS.at("Equal");
    const int s   = midi - 60;
    const int oct = (int)std::floor((double)s / 12.0);
    const int pc  = ((s % 12) + 12) % 12;
    const double fPure = (440.0 / eq[9]) * eq[pc] * std::pow(2.0, (double)oct);
    return 1200.0 * std::log2(calcFund(midi) / fPure);
}

} // namespace Tuning
