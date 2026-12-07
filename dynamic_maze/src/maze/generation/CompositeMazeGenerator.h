#pragma once
#include "IMazeGenerator.h"
#include "../solvability/ISolvabilityChecker.h"
#include "../Maze.h"
#include <cstdlib>
#include <random>
#include <vector>

class CompositeMazeGenerator: public IMazeGenerator{
private:

   struct Region{
      int startRow, startCol;
      int height,width;
   };

   IMazeGenerator& coarseGenerator;
   IMazeGenerator& fillGenerator;
   ISolvabilityChecker& checker;
   std::mt19937 rng{std::random_device{}()};
   int regionSize;

   int calcRegionSize(int rows, int cols) const;
   std::vector<std::vector<Region>> partitionRegions(int rows, int cols, int regionSize) const;
   void applySubMaze(Maze& mainMaze,const Maze& subMaze, const Region& region) const;
   void stitchRegions(Maze& mainMaze,const Maze& coarseMaze, const std::vector<std::vector<Region>>& regions);

public:
   CompositeMazeGenerator(IMazeGenerator& coarseGen, IMazeGenerator& fillGen, ISolvabilityChecker& checker):
      coarseGenerator(coarseGen), fillGenerator(fillGen), checker(checker){}

   void generate(Maze& maze) override;
};
