#include "KruskalGenerator.h"

void KruskalGenerator::generate(Maze &maze){
   int rows = maze.getRows(), cols = maze.getCols();
   int N = rows*cols;
   unionFind = new UnionFind(N);
   int totalOpen=0;

  std::vector<Wall*> walls;
  for(auto& wall:maze.getWalls()) walls.push_back(wall.get());
  std::shuffle(walls.begin(), walls.end(), rng);

  for(auto wall:walls){
     if(totalOpen>N) break;
     auto[a,b] = wall->getCells();
     auto[r1,c1] = a;
     auto [r2,c2] = b;
     int idx1 = r1*cols+c1, idx2 = r2*cols+c2;

     if(unionFind->unite(idx1, idx2)){
        wall->open();
        totalOpen++;
     }
  }
}
