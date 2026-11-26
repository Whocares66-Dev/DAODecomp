#pragma once
#include "Renderer/ObjectNodeLightReference.h"
#include "General/SafePointer.h"
#include "ECBase/ECDynArray.h"

namespace Renderer {
class LightList {
public:
    int comparator;
    unsigned int capacity;
    ECBase::ECDynArray<General::SafePointer<ObjectNodeLightReference> > references;

    void Erase(int id);  // 0x00464B50
};
}
