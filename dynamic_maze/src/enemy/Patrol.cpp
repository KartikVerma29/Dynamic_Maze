#include "Patrol.h"
#include "IEnemy.h"
#include "pathfinding/IPathfinder.h"
#include "LineOfSight.h"
#include <csignal>
#include <unordered_map>

Patrol::Patrol(std::vector<Position> route,IPathfinder& finder ,Position position, Direction direction):
   IEnemy(position, direction,2.0f), pathfinder(route,finder), astar(finder){}

bool Patrol::isDefeatable(const Direction& direction)const{
   return this->direction == direction && currState != PatrolState::CHASING;
}

void Patrol::transitionTo(PatrolState state){
   currState=state;
   cachedPath.clear();
   pathIndex=0;
}

void Patrol::replanTo(Maze &maze, IPathfinder &finder, const Position &playerPos){
   cachedPath = finder.findPath(maze, position, playerPos);
   pathIndex = (cachedPath.size()>1 && cachedPath[0]==position) ? 1:0;
}

void Patrol::onCaughtPlayer(){
   if(currState==PatrolState::RETURNING) return ;
   transitionTo(PatrolState::RETURNING);
}

void Patrol::update(Maze& maze, float deltaTime, const Position& playerPos) {
   if (isDefeated) return;
   auto snapToCell = [](const Position& p) {
      return Position(static_cast<int>(p.getX()), static_cast<int>(p.getY()));
   };

   switch (currState) {
      case PatrolState::PATROLLING: {
         bool inRange = position.distanceToE(playerPos) <= triggerRange * triggerRange;
         if (inRange) {
            bool hitLOS = LineOfSight::hasDirectionalLOS(maze, position, direction, playerPos, triggerRange);
            if (hitLOS) {
               chaseOrigin = snapToCell(position);
               lastKnownPos = snapToCell(playerPos);
               losLost = false;
               transitionTo(PatrolState::CHASING);
            }
         }
         break;
      }
      case PatrolState::CHASING: {
         if (position.distanceTo(chaseOrigin) >= MaxChaseDist) transitionTo(PatrolState::RETURNING);
         if (!losLost) {
            bool inDetect = position.distanceToE(playerPos) <= detectionRange * detectionRange;
            if (inDetect && LineOfSight::hasDirectionalLOS(maze, position, direction, playerPos, detectionRange)) {
               lastKnownPos = snapToCell(playerPos);
            } else {
               losLost = true;
            }
         }
         break;
      }
      case PatrolState::RETURNING:
         break;
   }

moveTimer += deltaTime;
   if (moveTimer >= moveInterval) {
      moveTimer = 0.0f;
      auto pathDone = [&]() {
         return cachedPath.empty() || pathIndex >= static_cast<int>(cachedPath.size());
      };

      switch (currState) {
         case PatrolState::PATROLLING: {
            if (pathDone()) {
               replanTo(maze, pathfinder, playerPos);
            }
            tryStepNext(maze);
            break;
         }
         case PatrolState::CHASING: {
            if (losLost && position == lastKnownPos) {
               transitionTo(PatrolState::RETURNING);
               replanTo(maze, astar, chaseOrigin);
               if (cachedPath.empty()) transitionTo(PatrolState::PATROLLING);
            } else if (!losLost || pathDone()) {
               replanTo(maze, astar, lastKnownPos);
               if (losLost && cachedPath.empty()) {
                  transitionTo(PatrolState::RETURNING);
               }
            }
            if (!(position == lastKnownPos)) {
               tryStepNext(maze);
            }
            break;
         }
         case PatrolState::RETURNING: {
            if (position == chaseOrigin) {
               transitionTo(PatrolState::PATROLLING);
               replanTo(maze, pathfinder, playerPos);
            } else if (pathDone()) {
               replanTo(maze, astar, chaseOrigin);
               if (cachedPath.empty()) {
                  transitionTo(PatrolState::PATROLLING);
               }
            }
            tryStepNext(maze);
            break;
         }
      }
      #ifndef NDEBUG
      static std::unordered_map<const Patrol*, std::pair<Position, int>> stallTracker;
      auto& [prevPos, stallCount] = stallTracker[this];
      if (prevPos == position) {
         if (++stallCount >= 3) {
            std::raise(SIGTRAP); // GDB breaks here; inspect *this
         }
      } else {
         prevPos = position;
         stallCount = 0;
      }
#endif
   }
}

#ifndef NDEBUG
EnemyTelemetry Patrol::getTelemetry() const {
   auto t = IEnemy::getTelemetry();
   float rayRange = 0.0f;
   if (currState == PatrolState::PATROLLING) {
      t.stateRole = TelemetryRole::PATROL;
      t.tag = "PAT";
      rayRange = triggerRange;
   } else if (currState == PatrolState::CHASING) {
      t.stateRole = losLost ? TelemetryRole::CHASE_COMMITTED : TelemetryRole::CHASE_LIVE;
      t.tag = losLost ? "COMM" : "LIVE";
      if (!losLost) rayRange = detectionRange;
      t.points.push_back({lastKnownPos, t.stateRole});
   } else {
      t.stateRole = TelemetryRole::RETURNING;
      t.tag = "RET";
   }
   if (rayRange > 0.0f) {
      Position dir = direction.toVector();
      Position end(position.getX() + dir.getX() * rayRange,position.getY() + dir.getY() * rayRange);
      t.lines.push_back({position, end, TelemetryRole::LOS});
   }
   if (currState != PatrolState::PATROLLING) {
      t.points.push_back({chaseOrigin, TelemetryRole::ANCHOR});
      t.circles.push_back({chaseOrigin, MaxChaseDist, TelemetryRole::ANCHOR});
   }
   return t;
}
#endif

