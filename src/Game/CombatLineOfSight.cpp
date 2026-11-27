#include "Combat.h"
#include "CCArea.h"
#include "CCObject.h"

// FUNCTION: 0x0067C700
bool __cdecl Combat::LineOfSightToPoint(CCObject *obj, float *point,
                                        unsigned int ignoreId) {
  CCArea *area = obj->GetArea();
  if (area != 0) {
    return area->LineOfSightRaised(&obj->position.x, point, ignoreId, 1.8f,
                                   1.8f, 0x24);
  }
  return false;
}
