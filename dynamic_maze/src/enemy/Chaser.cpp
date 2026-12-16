#include "Chaser.h"
#include <random>
#include "../core/Position.h"

Chaser::Chaser(IPathfinder& pathfinder, Position position, Direction direction): 
IEnemy(position,direction,3.0f), pathfinder(pathfinder){
   resampleTimer=resampleInterval; 
}

void Chaser::replanTo(Maze &maze, const Position &target){
   cachedPath=pathfinder.findPath(maze, position, target);
   pathIndex = (cachedPath.size()>1 && cachedPath[0]==position)?1:0;
}

Position Chaser::sampleFuzzyTarget(Maze &maze, const Position &playerPos){
   std::uniform_int_distribution<int> rowDist(playerPos.getX()-fuzzyRadius, playerPos.getX()+fuzzyRadius);
   std::uniform_int_distribution<int> colDist(playerPos.getY()-fuzzyRadius, playerPos.getY()+fuzzyRadius);

   auto isValid = [&](int r, int c){
      if(!maze.getCell(r,c)) return false;
      float dx=r-playerPos.getX();
      float dy=c-playerPos.getY();
      if(dx*dx+dy*dy<fuzzyRadius*fuzzyRadius) return true;
      return false;
   };
      for(int i=0; i<8; i++){
         int r=rowDist(rng), c=colDist(rng);
         if(isValid(r,c)) return Position(r,c);
      }
   return playerPos;
}

void Chaser::update(Maze& maze, float deltaTime, const Position& playerPos){
   #ifndef NDEBUG
   lastPlayerPos=playerPos;
   #endif

   moveTimer+=deltaTime;
   bool inRange = position.distanceToE(playerPos)<=detectionRadius*detectionRadius;
   if(!inRange) resampleTimer+=deltaTime;
   else resampleTimer=resampleInterval;

   if(moveTimer>=moveInterval){
      moveTimer=0;
      if(inRange) replanTo(maze,playerPos);
      else if(resampleTimer>=resampleInterval){
         resampleTimer=0;
         fuzzyTarget = sampleFuzzyTarget(maze, playerPos);
         replanTo(maze, fuzzyTarget);
      } else if(cachedPath.empty()){
         if(!(position==fuzzyTarget)) replanTo(maze, fuzzyTarget);
      }
      tryStepNext(maze);
   }
}

#ifndef NDEBUG
EnemyTelemetry Chaser::getTelemetry() const{
   auto t = IEnemy::getTelemetry();
   bool inRange = position.distanceToE(lastPlayerPos)<=detectionRadius*detectionRadius;
   t.stateRole = inRange ? TelemetryRole::CHASE_LIVE:TelemetryRole::FUZZY;
   t.tag = inRange ? "LIVE" : "FUZZ";
   t.circles.push_back({position, detectionRadius, TelemetryRole::DETECTION});
   t.circles.push_back({lastPlayerPos, fuzzyRadius, TelemetryRole::FUZZY});
   if (inRange) {
      t.lines.push_back({position, lastPlayerPos, TelemetryRole::CHASE_LIVE});
   }else {
      t.lines.push_back({position, fuzzyTarget, TelemetryRole::FUZZY});
      t.points.push_back({fuzzyTarget, TelemetryRole::FUZZY});
   }
   return t;
}
#endif