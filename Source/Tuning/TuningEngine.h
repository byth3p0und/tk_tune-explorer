#pragma once
#include <array>
#include <string>
#include <utility>
#include "Constants/Temperaments.h"

namespace Tuning {

struct BeatResult {
    double beatHz;
    int    n, m;
};

class TuningEngine {
public:
    TuningEngine();

    void setTemperament (const std::string& name);
    void setRefPitch    (double hz);
    void setStretch     (double s);

    const std::string&        getTemperamentName() const { return temperamentName; }
    double                    getRefPitch()        const { return refPitch; }
    double                    getStretch()         const { return stretch; }
    const Constants::Ratios&  getRatios()          const { return ratios; }

    double calcFund  (int midi) const;
    double calcRawB  (int midi) const;
    static double     partialF    (double fund, int n, double B);
    static BeatResult computeBeat (double f1, double f2);
    double centsFromEqual (int midi) const;

private:
    std::string        temperamentName;
    Constants::Ratios  ratios;
    double             refPitch { 440.0 };
    double             stretch  { 0.0 };
};

} // namespace Tuning
