#include "HuntAndKillGenerator.h"
#include <random>

std::vector<std::pair<int,int>> HuntAndKillGenerator::getUnvisit(Maze &maze, int row, int col){
   std::vector<std::pair<int,int>> result;
   int rows=maze.getRows(), cols=maze.getCols();
   std::vector<std::pair<int,int>> offsets = {{-1,0},{1,0},{0,-1},{0,1}};
    for (auto [dr, dc] : offsets) {
        int nr = row + dr, nc = col + dc;
        if (nr >= 0 && nr < rows && nc >= 0 && nc < cols) {
            if (!maze.getCell(nr, nc)->isVisited()) {
                result.push_back({nr, nc});
            }
        }
    }
    return result;
}

std::vector<std::pair<int,int>> HuntAndKillGenerator::getVisit(Maze &maze, int row, int col){
   std::vector<std::pair<int,int>> result;
   int rows=maze.getRows(), cols=maze.getCols();
   std::vector<std::pair<int,int>> offsets = {{-1,0},{1,0},{0,-1},{0,1}};
    for (auto [dr, dc] : offsets) {
        int nr = row + dr, nc = col + dc;
        if (nr >= 0 && nr < rows && nc >= 0 && nc < cols) {
            if (maze.getCell(nr, nc)->isVisited()) {
                result.push_back({nr, nc});
            }
        }
    }
    return result;
}

Wall* HuntAndKillGenerator::getWallbetween(Cell *cell, int row, int col, int nRow, int nCol){
   DirectionType dir;
    if (nRow < row) dir =  DirectionType::UP;
    else if (nRow > row) dir =  DirectionType::DOWN;
    else if (nCol < col) dir = DirectionType::LEFT;
    else dir = DirectionType::RIGHT;
    return cell->getWall(dir);
}

Cell* HuntAndKillGenerator::hunt(Maze &maze, int &firstUnvisitedRow){
   int rows=maze.getRows(), cols=maze.getCols();
   for(int r=firstUnvisitedRow; r<rows; r++){
      bool rowHasUnvisited = false;
      for(int c=0; c<cols; c++){
         Cell* cell = maze.getCell(r,c);
         if(!cell->isVisited()){
            rowHasUnvisited=true;
            auto visited = getVisit(maze, r,c);
            if(!visited.empty()){
               std::uniform_int_distribution<size_t> pick(0, visited.size()-1);
               auto [nr,nc] = visited[pick(rng)];
               Wall* wall = getWallbetween(cell, r,c,nr,nc);
               if(wall) wall->open();
               cell->setVisited(true);
               return cell;
            }
         }
      }
      if(!rowHasUnvisited && r==firstUnvisitedRow)
         firstUnvisitedRow++;
   }
   return nullptr;
}

void HuntAndKillGenerator::generate(Maze &maze){
   int rows=maze.getRows(), cols=maze.getCols();
   std::uniform_int_distribution<int> rowDist(0,rows-1);
   std::uniform_int_distribution<int> colDist(0, cols-1);

   int sRow = rowDist(rng);
   int sCol = colDist(rng);

   Cell* curr = maze.getCell(sRow, sCol);
   int firstUnvisitedRow = 0;
   curr->setVisited(true);

   while(curr!=nullptr){
      auto unvisited = getUnvisit(maze, curr->getRow(), curr->getCol());
      if(!unvisited.empty()){
         std::uniform_int_distribution<int> pick(0,unvisited.size()-1);
         auto [nr,nc] = unvisited[pick(rng)];
         Cell* next = maze.getCell(nr, nc);
         Wall* wall = getWallbetween(curr, curr->getRow(), curr->getCol(), nr, nc);
         wall->open();
         next->setVisited(true);
         curr=next;
      }else curr = hunt(maze, firstUnvisitedRow);
   }
}
