#include "GraphicsStructures/ObjectNode.h"

namespace GraphicsStructures {
class Morph {
public:
    void VisitResources(void* visitor);
};
}

// FUNCTION: 0x00543E30
void GraphicsStructures::Object::CollectResourceFootprint(void* visitor)
{
    if (rootNode) {
        rootNode->CollectResourceFootprint(visitor);
    }
    Multithreading::SynchSafePointer<Morph>& morph = morphRef;
    if (morph.IsValid()) {
        morph.Get()->VisitResources(visitor);
    }
}
