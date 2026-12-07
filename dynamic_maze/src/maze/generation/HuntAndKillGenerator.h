#pragma once
#include "IMazeGenerator.h"
#include <cstdlib>
#include "../Maze.h"
#include <random>
#include <vector>

class Wall;

class HuntAndKillGenerator: public IMazeGenerator{
private:
   std::mt19937 rng{std::random_device{}()};
   std::vector<std::pair<int,int>> getUnvisit(Maze& maze, int row, int col);
   std::vector<std::pair<int,int>> getVisit(Maze& maze, int row, int cols);
   Wall* getWallbetween(Cell* cell, int row, int col, int nRow, int nCol);
   Cell* hunt(Maze& maze, int& firstUnvisitedRow);
public:
   void generate(Maze& maze) override;
};
