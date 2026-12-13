#include "EnemySpawner.h"
#include <random>

std::unique_ptr<IEnemy> EnemySpawner::spawn(const Maze &maze, int currentLvl,const Player& player, const std::vector<std::unique_ptr<IEnemy>> &activeEnemies){
   std::optional<EnemyType> type = pickEnemyType(currentLvl, activeEnemies);
   if(!type) return nullptr;
   std::optional<Position> pos = pickSpawnPosition(maze, player.getPosition(), activeEnemies);
   if(!pos) return nullptr;
   std::optional<Direction> dir = pickInitDirection(maze, *pos);

   SpawnRequest request = {*type, *pos, *dir};
   if(type == EnemyType::PATROL) request.route = pickPatrolRoute(*pos, maze);
   return factory.create(request, player);
}

std::optional<Position> EnemySpawner::pickSpawnPosition(const Maze &maze, Position playerPos, const std::vector<std::unique_ptr<IEnemy>> &activeEnemies){
   int rows=maze.getRows(), cols=maze.getCols();
   constexpr float minDistSq = static_cast<float>(MIN_SAFE_DISTANCE*MIN_SAFE_DISTANCE);
   auto isValid = [&](int r, int c){
      if(!maze.getCell(r, c)) return false;
      float dx=r-playerPos.getX();
      float dy=c-playerPos.getY();
      if(dx*dx+dy*dy<minDistSq) return false;
      for(const auto& e:activeEnemies){
         if(e && static_cast<int>(e->getPosition().getX())==r && static_cast<int>(e->getPosition().getY())==c) return false;
      }
      return true;
   };

   std::uniform_int_distribution<int> rowDist(0,rows-1);
   std::uniform_int_distribution<int> colDist(0,cols-1);
   for(int i=0; i<32; i++){
      int r=rowDist(rng), c=colDist(rng);
      if(isValid(r, c)) return Position(r,c);
   }
   static int failed=0;
   failed++;
   std::printf("\n %d Fast Path failed, fallback to full grid scan\n", failed);
   std::vector<Position> valid;
   for(int r=0; r<rows; r++){
      for(int c=0; c<cols; c++){
         if(isValid(r,c)) valid.emplace_back(static_cast<float>(r), static_cast<float>(c));
      }
   }
   if(valid.empty()) return std::nullopt;

   std::uniform_int_distribution<size_t> pick(0, valid.size()-1);
   return valid[pick(rng)];
}

std::optional<EnemyType> EnemySpawner::pickEnemyType(int currentLvl, const std::vector<std::unique_ptr<IEnemy>> &activeEnemies){
   std::array<int, static_cast<size_t>(EnemyType::count)> counts{};
   int totalActive = 0;
   for (const auto& e : activeEnemies) {
      if (!e) continue;
      counts[static_cast<size_t>(e->getType())]++;
      totalActive++;
   }
   //CHASER = 0, PATROL = 1, BLOCKER = 2
   //EnemyTpye::count = 4 work as number of types
   int maxEnemies = BASE_ENEMIES * currentLvl;
   if (totalActive >= maxEnemies) return std::nullopt;

   if (counts[static_cast<size_t>(EnemyType::CHASER)] < currentLvl) {
      return EnemyType::CHASER;
   }

   bool canPatrol  = counts[static_cast<size_t>(EnemyType::PATROL)]  < maxEnemies - 2;
   bool canBlocker = counts[static_cast<size_t>(EnemyType::BLOCKER)] < maxEnemies - 2;

   if (canPatrol && canBlocker) {
      return (rng() & 1) ? EnemyType::PATROL : EnemyType::BLOCKER;
   }
   if (canPatrol)  return EnemyType::PATROL;
   if (canBlocker) return EnemyType::BLOCKER;
   return std::nullopt;
}

Direction EnemySpawner::pickInitDirection(const Maze &maze, const Position pos){
   auto c = maze.getCell(pos.getX(), pos.getX());
   for(auto dir:ALL_DIRECTIONS){
      if(c->hasOpenWall(dir)) return dir;
   }
   return DirectionType::UP;
}

std::vector<Position> EnemySpawner::pickPatrolRoute(const Position pos, const Maze &maze){
   std::vector<Position> route;
   route.reserve(3);
   route.push_back(pos);

   int r0=pos.getY(), c0=pos.getY();
   int rMin = std::max(0,r0-PATROL_RADIUS);
   int rMax = std::min(maze.getRows()-1, r0+PATROL_RADIUS);
   int cMin = std::max(0, c0-PATROL_RADIUS);
   int cMax = std::min(maze.getCols()-1, c0+PATROL_RADIUS);
   constexpr int radiusSq = PATROL_RADIUS*PATROL_RADIUS;

   std::uniform_int_distribution<int> rDist(rMin,rMax);
   std::uniform_int_distribution<int> cDist(cMin, cMax);

   for(int wp=0; wp<2; wp++){
      for(int i=0; i<16; i++){
         int r=rDist(rng), c=cDist(rng);
         int dr=r-r0, dc=c-0;
         if(dr*dr+dc*dc>radiusSq || !maze.getCell(r, c)) continue;

         Position cand(r,c);
         if(std::find(route.begin(), route.end(), cand)==route.end()){
            route.push_back(cand);
            break;
         }
      }
   }
   return route;
}

