#pragma once
#include "../core/Position.h"
#include <vector>

enum class TelemetryRole{
   PATROL, CHASE_LIVE, CHASE_COMMITTED, RETURNING, FUZZY, ANCHOR, PATH, DETECTION, LOS
};

struct DebugCircle{
      Position center;
      float radius;
      TelemetryRole role;
   };
struct DebugLine{
   Position from;
   Position to;
   TelemetryRole role;
};
struct DebugPoint{
   Position pos;
   TelemetryRole role;
};

class EnemyTelemetry{
public:
   TelemetryRole stateRole;
   const char* tag="";
   std::vector<DebugPoint> points;
   std::vector<DebugLine> lines;
   std::vector<DebugCircle> circles;
};
