// Candidate for 0x00542960 GraphicsStructures::Object::SetForceUpdate. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "GraphicsStructures/Object.h"
// FUNCTION: 0x00542960
void GraphicsStructures::Object::SetForceUpdate(bool force)
{
    forceUpdate = force;
}
