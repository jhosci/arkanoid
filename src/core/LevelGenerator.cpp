#include "LevelGenerator.h"
#include <algorithm>
#include <cmath>
#include <numbers>

// map [low, high] to [0,1]
void LevelGenerator::normalize(CellValues& values) {
    const float low  = *std::ranges::min_element(values);
    const float high = *std::ranges::max_element(values);
    const float range = high - low;

    for (std::size_t i = 0; i < values.size(); ++i) {
        if (range > 0.f) {
            values[i] = (values[i] - low) / range;
        } else {
            values[i] = 0.f;
        }
    }
}

// plots and sums every function, normalizes them and the sum
LevelGenerator::CellValues LevelGenerator::sample(const std::vector<XyzFunction>& functions) {
    CellValues finalGrid(COLUMNS * ROWS, 0.f);

    // for every function in functions
    for (const XyzFunction& function : functions) {
        CellValues current(finalGrid.size());

        // for each row
        for (int row = 0; row < ROWS; ++row)
            // for each column
            for (int col = 0; col < COLUMNS; ++col)
                current[row * COLUMNS + col] = function(col, row);

        normalize(current);   // normalize and add them to final grid
        for (std::size_t i = 0; i < finalGrid.size(); ++i) finalGrid[i] += current[i];
    }
    normalize(finalGrid); // since it now holds vals [0,numberOfFunctions] normalize again
    return finalGrid;
}

void LevelGenerator::mirror(CellValues& values) {
    for (int row = 0; row < ROWS; ++row)
        for (int col = 0; col < COLUMNS / 2; ++col)
            values[row * COLUMNS + (COLUMNS - 1 - col)] = values[row * COLUMNS + col];
}

Layout LevelGenerator::toLayout(const CellValues& values, const LevelParameters& parameters) {
    const int cells = static_cast<int>(values.size());
    // calc number of bricks (at least 1)
    const int count = std::clamp(static_cast<int>(std::lround(parameters.fillRatio * cells)), 1, cells);

    // sort the values descending
    CellValues sorted = values;
    std::ranges::sort(sorted, std::greater<>{});
    const float threshold = sorted[count - 1];   // the count-th largest value

    // every cell at or above the threshold is kept, so mirrored twins (equal values) are never split; ties can make the brick count slightly exceed `count`
    const float span = sorted.front() - threshold;   // sorted.front() is the real maximum
    Layout layout(values.size(), 0);

    for (std::size_t i = 0; i < values.size(); ++i) {
        if (values[i] < threshold) continue;

        // Normalize value to [0, 1] above threshold (falls back to 0 when all bricks are equal)
        float t = 0.f;
        if (span > 0.f) { // division by 0 warden
            t = (values[i] - threshold) / span;
        }

        layout[i] = 1 + std::min(parameters.maxHP - 1, static_cast<int>(t * parameters.maxHP));
    }

    return layout;
}

// Another function that takes a function and returns a function of distance to the function (lol)
// Height map that peaks along `curve` (row = curve(col)) and falls off with vertical distance.
LevelGenerator::XyzFunction LevelGenerator::distanceToCurve(std::function<float(float)> curve) {
    return [curve](int col, int row) {
        return -std::abs(static_cast<float>(row) - curve(static_cast<float>(col)));
    };
}

// functions generator, takes rng returns functions
LevelGenerator::XyzFunction LevelGenerator::randomFunction(std::mt19937& rng) {
    // any parameters that can be used
    std::uniform_real_distribution<float> frequency(0.3f, 1.2f);
    std::uniform_real_distribution<float> phase(0.f, 2.f * std::numbers::pi_v<float>);
    std::uniform_real_distribution<float> slope(-1.f, 1.f);
    std::uniform_real_distribution<float> amplitude(1.f, 3.f);
    std::uniform_real_distribution<float> rowPosition(0.f, ROWS - 1.f);

    // conjure a function type
    switch (std::uniform_int_distribution<int>(0, 3)(rng)) {
        case 0: {   // sine ridge
            const float amp = amplitude(rng);
            const float f = frequency(rng);
            const float p = phase(rng);
            return distanceToCurve([=](float x) { return ROWS / 2.f + amp * std::sin(f * x + p); });
        }
        case 1: {   // line ridge
            const float left = rowPosition(rng);
            const float right = rowPosition(rng);
            return distanceToCurve([=](float x) { return left + (right - left) * x / (COLUMNS - 1); });
        }
        case 2: {   // sine stripes 
            const float fx = frequency(rng);
            const float fy = frequency(rng);
            const float p = phase(rng);
            return [=](int col, int row) { return std::sin(fx * col + fy * row + p); };
        }
        default: {   // ramp
            const float a = slope(rng);
            const float b = slope(rng);
            return [=](int col, int row) { return a * col + b * row; };
        }
    }
}

// the great contraption
Layout LevelGenerator::generate(int level) const {
    const LevelParameters parameters = LevelParameters::forLevel(level);
    std::mt19937 rng(static_cast<std::mt19937::result_type>(level));

    const int functionCount = std::min(4, 1 + std::max(level, 1) / 3);
    std::vector<XyzFunction> functions;
    for (int i = 0; i < functionCount; ++i) functions.push_back(randomFunction(rng));

    CellValues values = sample(functions);
    mirror(values);
    return toLayout(values, parameters);
}