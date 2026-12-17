#pragma once
#include "../maze/Maze.h"
#include "../events/events/WallStateChangedEvent.h"
#include "../events/IEventListener.h"
#include "../core/Direction.h"
#include "../core/Position.h"
#include "../core/VisualComponent.h"

#ifndef NDEBUG
#include "EnemyTelemetry.h"
#endif

enum class EnemyType{CHASER, PATROL, BLOCKER, count};

class IEnemy:public IEventListener<WallStateChangedEvent>{
protected:
   VisualComponent visual;
   Position position;
   Direction direction;
   std::vector<Position> cachedPath;
   int pathIndex=0;
   bool isDefeated=false;
   
   bool isWallOnPath(const WallStateChangedEvent& event) const;
   void stepTo(Position nextStep);
   bool tryStepNext(Maze& maze);
public:
   IEnemy(Position position, Direction direction, float visualSpeed):
      visual(position,visualSpeed),
      position(position), direction(direction){}
   
   virtual void update(Maze& maze, float deltaTime, const Position& playerPos) = 0;
   virtual bool isDefeatable(const Direction& direction, const FloatPos& playerPos) const = 0;

   void onEvent(const WallStateChangedEvent &event) override;
   virtual EnemyType getType()const =0;
   Position getPosition() const{
      return position;
   };
   Direction getDirection() const{
      return direction;
   }
   bool getIsDefeated() const{
      return isDefeated;
   };
   void setDefeated(){
      isDefeated=true;
   }
   
   void updateVisual(float deltaTime) { visual.update(deltaTime); }
   FloatPos getRenderPosition() const { return visual.getRenderPosition();}
   virtual void onCaughtPlayer(){}
   virtual ~IEnemy() = default;
   #ifndef NDEBUG
   virtual EnemyTelemetry getTelemetry() const;
   #endif
};

