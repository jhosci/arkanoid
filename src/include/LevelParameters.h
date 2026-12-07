#pragma once

// these are parameters based on which a level will be crated 
/// @param float fillRatio - fraction of cells that hold a brick
/// @param int maxHP
/// @param float ballSpeed
struct LevelParameters {
    float fillRatio;
    int maxHP;
    float ballSpeed;

    // named constructor: level -> parameters
    static LevelParameters forLevel(int level);
};

