#pragma once
#include "IEnemy.h"
#include "pathfinding/IPathfinder.h"
#include <random>
#ifndef NDEBUG
#include "EnemyTelemetry.h"
#endif

class Chaser : public IEnemy
{
private:
   IPathfinder& pathfinder;
   float moveTimer=0.0f;
   static constexpr float moveInterval = 0.4f;
   static constexpr float resampleInterval=1.5f;

   float detectionRadius=2, fuzzyRadius=1, resampleTimer;
   std::minstd_rand rng{std::random_device{}()};
   Position fuzzyTarget;
   Position sampleFuzzyTarget(Maze& maze, const Position& playerPos);
   void replanTo(Maze& maze, const Position& target);
   
   #ifndef NDEBUG 
   Position lastPlayerPos;
   #endif
public:
   Chaser(IPathfinder& pathfinder, Position position, Direction direction);
   
   void update(Maze &maze, float deltaTime, const Position& playerPos) override;
   EnemyType getType() const override{ return EnemyType::CHASER ;}
   bool isDefeatable(const Direction&,const FloatPos&) const override{
      return false;
   };
   #ifndef NDEBUG
   EnemyTelemetry getTelemetry() const override;
   #endif
};
