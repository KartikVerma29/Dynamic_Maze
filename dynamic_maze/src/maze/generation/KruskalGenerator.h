#pragma once
#include "IMazeGenerator.h"
#include "UnionFind.h"
#include <cstdlib>
#include <random>
#include "../Maze.h"

class Wall;

class KruskalGenerator : public IMazeGenerator {
private:
   UnionFind* unionFind;
   std::mt19937 rng{std::random_device{}()};
public:
   void generate(Maze& maze) override;

};
