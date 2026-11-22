#pragma once
#include "GraphicsStructures/ObjectNode.h"

#ifndef __PLACEMENT_NEW_INLINE
#define __PLACEMENT_NEW_INLINE
inline void operator delete(void*, void*) throw() {}
#endif

namespace GraphicsStructures {
class ObjectNodeSnaptoPoint : public ObjectNode {
public:
    ObjectNodeSnaptoPoint(void* owner, void* blueprint)
        : ObjectNode(static_cast<Object*>(owner), static_cast<ObjectNodeBlueprint*>(blueprint)) {}
    virtual void GetMemoryFootprint(int* size, int* shared);
    static void* Create(void* where, void* owner, void* blueprint);
};
}
