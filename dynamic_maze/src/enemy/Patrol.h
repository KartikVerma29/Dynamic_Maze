#pragma once
#include "pathfinding/IPathfinder.h"
#include "pathfinding/PatrolPathfinder.h"
#include "IEnemy.h"
#ifndef NDEBUG
#include "EnemyTelemetry.h"
#endif

enum class PatrolState{PATROLLING, CHASING, RETURNING};

class Patrol : public IEnemy{
private:
   PatrolPathfinder pathfinder;
   IPathfinder& astar;

   float triggerRange=2, detectionRange=4, MaxChaseDist=6;
   float moveTimer=0.0f, moveInterval=0.6f;

   //FSM
   PatrolState currState=PatrolState::PATROLLING;
   Position chaseOrigin, lastKnownPos;
   bool losLost=true;

   void transitionTo(PatrolState state);
   void replanTo(Maze& maze, IPathfinder& finder, const Position& playerPos);

public:
   Patrol(std::vector<Position> route,IPathfinder& finder ,Position position, Direction direction);

   EnemyType getType() const override{ return EnemyType::PATROL ;}
   void update(Maze &maze, float deltaTime, const Position& playerPos) override;
   void onCaughtPlayer() override;
   bool isDefeatable(const Direction &direction,const FloatPos& playerPos) const override;
   PatrolState getState() const{ return currState;}
   #ifndef NDEBUG
   EnemyTelemetry getTelemetry() const override;
   #endif
};
