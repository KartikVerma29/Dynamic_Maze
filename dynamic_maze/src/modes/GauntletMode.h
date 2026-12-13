#pragma once
#include "IGameMode.h"
#include "../enemy/IEnemy.h"
#include "../player/Lives.h"
#include "../collision/CollisionDetector.h"
#include "../enemy/pathfinding/IPathfinder.h"
#include "../events/events/EnemyDefeatedEvent.h"
#include "../scoring/GauntletScoreCalculator.h"
#include "../events/IEventListener.h"
#include "../events/events/PlayerHitEvent.h"
#include "../enemy/spawning/EnemyFactory.h"
#include "../enemy/spawning/EnemySpawner.h"
#include <cstdio>
#include <memory>

class GauntletMode:public IGameMode, public IEventListener<PlayerHitEvent>
{
private:
   std::vector<std::unique_ptr<IEnemy>> enemies;
   std::vector<float> respawnTimers;
   static constexpr int BASE_ENEMIES =5;
   int maxEnemies=BASE_ENEMIES;

   Lives lives{3,3};
   float survivalTime=0;
   GauntletScoreCalculator& gauntletScorer;   
   
   std::unique_ptr<CollisionDetector> collisionDetector;
   float invincibilityTime = 0.0f;
   void spawnEnemy(int slotIndex);
   EnemyFactory enemyFactory;
   EnemySpawner spawner;
   // void rebuildCollisionDetector();

public:

   GauntletMode(UIManager& uiManager ,IMazeMutator& mutator, 
         GauntletScoreCalculator& scorer, EventManager& eventManager, 
         IMazeGenerator& generator, IPathfinder& finder, IMazePostProcessor& postProcessor,int startLevel=1):
      IGameMode(mutator, scorer, eventManager, generator, uiManager, postProcessor), 
      gauntletScorer(scorer), enemyFactory(finder, eventManager), spawner(enemyFactory){}

   void init() override;
   void cleanup() override;
   void onEnter() override;
   void onEvent(const PlayerHitEvent&) override;
   void onExit() override;
   void update(float deltaTime) override;
   void render(IRenderer& renderer) override;
   bool isFinished() const override{ return finished;}
};
