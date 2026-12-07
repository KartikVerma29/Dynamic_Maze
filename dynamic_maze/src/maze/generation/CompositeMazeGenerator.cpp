#include "CompositeMazeGenerator.h"
#include <iostream>
#include <random>

int CompositeMazeGenerator::calcRegionSize(int rows, int cols) const{
   int scale = std::floor(std::sqrt(std::min(rows, cols)));
   scale = std::clamp(scale, 2, std::min(rows,cols));
   return scale;
}

std::vector<std::vector<CompositeMazeGenerator::Region>> CompositeMazeGenerator::partitionRegions(int rows, int cols, int regionSize) const{
   int coarseRows = std::max(1, rows/regionSize);
   int coarseCols = std::max(1,cols/regionSize);
   std::vector<std::vector<Region>> results(coarseRows, std::vector<Region>(coarseCols)) ;

   for(int r=0; r<coarseRows; r++){
      int startRow = r*regionSize;
      int height=0;
      if(r==coarseRows-1){
         height=rows-startRow;
      }else height=regionSize;

      for(int c=0; c<coarseCols; c++){
         int startCol = c*regionSize;
         int width=0;
         if(c==coarseCols-1) width=cols-startCol;
         else width = regionSize;
         results[r][c] = Region{startRow, startCol, height, width};
      }
   }
   return results;
}

void CompositeMazeGenerator::applySubMaze(Maze &mainMaze,const Maze &subMaze, const Region &region) const{
   for(const auto& wall : subMaze.getWalls()){
      if(!wall->getIsOpen()) continue;
      auto [a,b] = wall->getCells();
      auto cell = mainMaze.getCell(a.first+region.startRow, a.second+region.startCol);
      auto w = cell->getWall(cell->getDirection(b.first+region.startRow, b.second+region.startCol));
      w->open();
   }
}

void CompositeMazeGenerator::stitchRegions(Maze &mainMaze, const Maze &coarseMaze, const std::vector<std::vector<Region>> &regions){

   for(const auto& wall: coarseMaze.getWalls()){
      if(!wall->getIsOpen()) continue;

      auto [a,b] = wall->getCells();
      if(a.first>b.first || (a.first==b.first && a.second>b.second)) std::swap(a,b);
      auto [r1,c1] = a;
      auto [r2,c2] = b;
      
      const Region& regA = regions[r1][c1];
      if(r2==r1+1){
         int row = regA.startRow + regA.height-1;
         int doors = std::max(1, regA.width/3);
         for(int i=0; i<doors; i++){
            int lo = regA.startCol + (i*regA.width)/doors;
            int hi = regA.startCol + ((i+1)*regA.width)/doors-1;
            std::uniform_int_distribution<int> colDist(lo,hi);
            Cell* cell = mainMaze.getCell(row, colDist(rng));
            Wall* w = cell->getWall(DirectionType::DOWN);
            w->open();
         }
      }else if(c2==c1+1){
         int col = regA.startCol + regA.width-1;
         int doors = std::max(1, regA.height/3);
         for(int i=0; i<doors; i++){
            int lo = regA.startRow + (i*regA.height)/doors;
            int hi = regA.startRow + ((i+1)*regA.height)/doors-1;
            std::uniform_int_distribution<int> rowDist(lo,hi);
            Cell* cell = mainMaze.getCell(rowDist(rng), col);
            Wall* w = cell->getWall(DirectionType::RIGHT);
            w->open();
         }
      }
   }
}

void CompositeMazeGenerator::generate(Maze &maze){
   int rows = maze.getRows(), cols = maze.getCols();
   regionSize = calcRegionSize(rows,cols);
   std::vector<std::vector<Region>> regions = partitionRegions(rows, cols, regionSize);

   int coarseRows = std::max(1, rows/regionSize);
   int coarseCols = std::max(1,cols/regionSize);
   Maze coarseMaze(coarseRows, coarseCols);
   coarseGenerator.generate(coarseMaze);

   for(auto it:regions){
      for(auto region:it){
         Maze subMaze(region.height, region.width);
         fillGenerator.generate(subMaze);
         applySubMaze(maze, subMaze, region);
      }
   }
   stitchRegions(maze, coarseMaze,regions);

   if(!checker.isSolvable(maze, Position{0,0}, {1.0f*rows-1, 1.0f*cols-1})){
      std::cerr<<"NO EXIT"<<std::endl;
   }
}
