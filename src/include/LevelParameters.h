#pragma once

// these are parameters based on which a level will be crated 
/// @param float fillRatio 
/// @param int maxHP
/// @param float ballSpeed
struct LevelParameters {
    float fillRatio;
    int maxHP;
    float ballSpeed;
}

// func to return LevelParameters with increaseed difficulty basaed on level
LevelParameters parametersForLevel(int level);