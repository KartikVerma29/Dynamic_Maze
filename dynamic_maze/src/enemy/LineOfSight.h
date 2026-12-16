#pragma once
#include "../maze/Maze.h"
#include "../core/Position.h"
#include "../core/Direction.h"
#include <utility>

class LineOfSight{
private:
   static std::pair<int,int> gridCoords(Position pos){
      return std::make_pair(static_cast<int>(pos.getX()), static_cast<int>(pos.getY()));
   }
public:
   static inline bool hasDirectionalLOS(const Maze& maze, Position from, Direction facing, Position to, int maxRange){
      if(from == to) return true;
      auto [fromR, fromC] = gridCoords(from);
      auto [toR, toC] = gridCoords(to);
      auto [dr, dc] = gridCoords(facing.toVector());
      int diffR = toR-fromR, diffC=toC-fromC;

      int collinear = diffR*dc - diffC*dr;
      if(collinear!=0) return false;
      int steps = diffR*dr + diffC*dc;
      if(steps<=0 || steps>maxRange) return false;
      auto[r,c] = gridCoords(from);
      for(int i=0; i<steps; i++){
         auto cell = maze.getCell(r,c);
         if(!cell || !cell->hasOpenWall(facing.getType())) return false;
         r+=dr;
         c+=dc;
      }
      return true;
   }
};
