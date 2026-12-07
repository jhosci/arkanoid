#include "LevelParameters.h"
#include <algorithm>

LevelParameters LevelParameters::forLevel(int level) {
    const int n = std::max(level, 1) - 1; // so that 0 level gets lv1 speed and such
    return {
        // fill from 35% to amx 85%, raising 5%/lvl
        std::min(0.85f, 0.35f + 0.05f * n),
        // maxHP of brick is 5, raising 1 per 2lvls
        std::min(5, 1 + n / 2),
        // ball speed from 400 to 700, raising 25/lvl [px/s]
        std::min(700.f, 400.f + 25.f * n)
    };    
}