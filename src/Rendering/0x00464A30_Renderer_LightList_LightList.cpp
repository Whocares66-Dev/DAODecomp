// Candidate for 0x00464A30 Renderer::LightList::LightList. Check: python tools/daocheck.py <this file>

#include "General/SafePointer.h"
#include "ECBase/ECDynArray.h"

namespace Renderer {
class ObjectNodeLightReference;
}

namespace Renderer {
class LightList {
public:
    void* comparator;
    unsigned int capacity;
    ECBase::ECDynArray<General::SafePointer<Renderer::ObjectNodeLightReference> > references;
    LightList();
};
}

// FUNCTION: 0x00464A30
Renderer::LightList::LightList() : references(0) {
}
