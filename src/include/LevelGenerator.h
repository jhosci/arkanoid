#pragma once
#include "Layout.h"
#include "LevelParameters.h"
#include <random>
#include <vector>
#include <functional> // what even is it

/*
The most wicked and bewildering thing of this project, behold:
conjures a random (but not really, seeded with lvl number) NUM generator,
so lvl 7 is always the same lvl 7, no surprises

then it makes 1 + (1 for every 3 levels) functions z = f(x,y), 4 at most, each one is either:
    - a sine ridge    (bricks follow a wavy line)
    - a line ridge    (bricks follow a straight line)
    - sine stripes    (diagonal bands, a wave over the whole grid)
    - a ramp          (a plane, strong in one corner, weak in the opposite one)
with parameters like frequency or slope drawn from bounded NUMs

for each function it calculates every cellValue -> maps them onto [0,1] -> adds it to the final grid
then it normalizes that [0,1] sum again (essentially a heatmap of overlapping curves/planes)
THEN the left half gets copied onto the right one, because symmetry looks smart
THEN it sorts the cells descending, finds the value of the fillRatio-th one,
and keeps everything at or above it (ties can sneak in a few extra bricks)
-> maps the floats to ints [1, maxHP]
THEN it can be put through LevelBuilder that actually makes them bricks
*/
class LevelGenerator {
    public:
        // multivariable functions - THAT'S real overengineering
        using XyzFunction = std::function<float(int column, int row)>;
        using CellValues = std::vector<float>;

        Layout generate(int level) const;

        // steps in the middle - public only for tests
        
        static CellValues sample(const std::vector<XyzFunction>& functions);   // a bunch of functions -> cellValues in [0,1]
        static void mirror(CellValues& values);                       // left half onto right half
        static Layout toLayout(const CellValues& values, const LevelParameters& parameters); // conjures the final vector of ints, later hexed into bricks
    private:
        static XyzFunction distanceToCurve(std::function<float(float)> curve);

        static XyzFunction randomFunction(std::mt19937& rng);
        static void normalize(CellValues& values);


}; 

