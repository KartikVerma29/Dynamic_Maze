#pragma once
#include "EnemyFactory.h"
#include "../../player/Player.h"
#include <optional>
#include <random>
#include <vector>
#include <cmath>

class EnemySpawner{
private:
   EnemyFactory& factory;
   std::mt19937 rng{std::random_device{}()};
   static constexpr int BASE_ENEMIES = 5;
   static constexpr int MIN_SAFE_DISTANCE=3;
   static constexpr int PATROL_RADIUS=5;
   std::optional<EnemyType> pickEnemyType(int currentLvl,const std::vector<std::unique_ptr<IEnemy>>& activeEnemies);
   std::optional<Position> pickSpawnPosition(const Maze& maze, Position playerPos,const std::vector<std::unique_ptr<IEnemy>>& activeEnemies);
   Direction pickInitDirection(const Maze& maze, const Position pos);
   std::vector<Position> pickPatrolRoute(const Position pos, const Maze& maze);
public:
   EnemySpawner(EnemyFactory& factory): factory(factory){
      
   }

   std::unique_ptr<IEnemy> spawn(const Maze& maze, int currentLvl,const Player& player, const std::vector<std::unique_ptr<IEnemy>>& activeEnemies);

};
