#pragma once
#include "../events/EventManager.h"
#include "../events/events/PlayerMovedEvent.h"
#include "../maze/solvability/ISolvabilityChecker.h"
#include "../maze/Maze.h"

class AutoPilot{
private:
    EventManager& eventManager;
    ISolvabilityChecker& checker;
    std::vector<Position> path;
    size_t pathIdx=0;
    float moveTimer = 0.0f;
    float moveInterval;

public:

    AutoPilot(EventManager& em, ISolvabilityChecker& checker, float interval=0.1f):
        eventManager(em), checker(checker),moveInterval(interval){}

    void replan(Maze& maze, Position from, Position to){
        path = checker.getPath(maze, from, to);
        pathIdx = (path.size()>1 && path[0]==from) ? 1:0;
    }

    void update(float dt, Maze& maze, Position current, Position exit){
        if(path.empty() || pathIdx >= path.size()) replan(maze, current, exit);
      if(path.empty() || pathIdx >= path.size()) return;

      moveTimer += dt;
      if(moveTimer < moveInterval) return;
      moveTimer = 0.0f;

      Position next = path[pathIdx];
      int dr = (int)next.getX() - (int)current.getX();
      int dc = (int)next.getY() - (int)current.getY();
      DirectionType dir;
      if(dr==-1) dir=DirectionType::UP;
      else if(dr==1) dir=DirectionType::DOWN;
      else if(dc==1) dir=DirectionType::RIGHT;
      else if(dc==-1) dir=DirectionType::LEFT;
      else { replan(maze, current, exit); return; }

      pathIdx++;
      eventManager.publish(PlayerMovedEvent{Direction(dir), Position()});
    }

};