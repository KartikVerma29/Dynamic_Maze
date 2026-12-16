#include "InputHandler.h"

void InputHandler::update(){
   auto dir = readKeyboard();
   if(dir.has_value()){
      eventManager.publish(PlayerMovedEvent{dir.value(), Position()});
   }
}

std::optional<Direction> InputHandler::readKeyboard() {
    if (IsKeyPressed(KEY_UP)    || IsKeyPressed(KEY_W)) return Direction(DirectionType::UP);
    if (IsKeyPressed(KEY_DOWN)  || IsKeyPressed(KEY_S)) return Direction(DirectionType::DOWN);
    if (IsKeyPressed(KEY_LEFT)  || IsKeyPressed(KEY_A)) return Direction(DirectionType::LEFT);
    if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) return Direction(DirectionType::RIGHT);
    return std::nullopt;
}
#ifndef NDEBUG
bool InputHandler::isToggleDebugPressed(){
   if(IsKeyPressed(KEY_F3)) return true;
   return false;
}
#endif