#pragma once
#include "../pathfinding/IPathfinder.h"
#include "../../events/EventManager.h"
#include "../../events/events/WallStateChangedEvent.h"
#include "../../player/Player.h"
#include "../IEnemy.h"
#include "../Chaser.h"
#include "../Blocker.h"
#include "../Patrol.h"
#include <cstdio>
#include <memory>

struct SpawnRequest{
   EnemyType type;
   Position pos;
   Direction dir;
   std::vector<Position> route={};
};

class EnemyFactory{
private:
   IPathfinder& pathfinder;
   EventManager& eventManager;

public:
   EnemyFactory(IPathfinder& pathfinder, EventManager& eventManager) : pathfinder(pathfinder), eventManager(eventManager) {}
   std::unique_ptr<IEnemy> create(SpawnRequest request,const Player& playerPos);
};
