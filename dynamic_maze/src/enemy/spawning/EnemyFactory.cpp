#include "EnemyFactory.h"

std::unique_ptr<IEnemy> EnemyFactory::create(SpawnRequest request,const Player& playerPos){
   std::unique_ptr<IEnemy> enemy;
   switch (request.type) {
      case EnemyType::CHASER:
         enemy = std::make_unique<Chaser>(pathfinder, request.pos, request.dir, playerPos);
         break;
      case EnemyType::BLOCKER:
         enemy = std::make_unique<Blocker>(request.pos,request.dir);
         break;
      case EnemyType::PATROL:
         enemy = std::make_unique<Patrol>(request.route, pathfinder, request.pos, request.dir);
         break;
      default: std::printf("Unknown Enemies Type\n"); return nullptr;
   }
   eventManager.subscribe<WallStateChangedEvent>(*enemy);
   return enemy;
}


