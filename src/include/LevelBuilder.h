// the most basic playable level will be just a grid full of std bricks
// soon™ there will be drawing levels from file input
#pragma once
#include "Brick.h"
#include "Layout.h"
#include <vector>
#include <memory>


class LevelBuilder {
    private:
        vector2d brickSize_;
        float topMargin_;

        vector2d brickPosition(int column, int row) const;
        
    public:
        LevelBuilder(vector2d arenaSize);

        std::vector<std::unique_ptr<Brick>> build(const Layout& layout) const;

        std::vector<std::unique_ptr<Brick>> demoLevel() const;
};