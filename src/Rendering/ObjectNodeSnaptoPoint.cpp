#include "GraphicsStructures/ObjectNodeSnaptoPoint.h"

// From
// src/Rendering/0x005B0650_GraphicsStructures_ObjectNodeSnaptoPoint_ObjectNodeSnaptoPoint.cpp
// FUNCTION: 0x005B0650
void *GraphicsStructures::ObjectNodeSnaptoPoint::Create(void *where,
                                                        void *owner,
                                                        void *blueprint) {
  void *result = 0;
  void *p = where;
  result =
      new (where) GraphicsStructures::ObjectNodeSnaptoPoint(owner, blueprint);
  return result;
}
