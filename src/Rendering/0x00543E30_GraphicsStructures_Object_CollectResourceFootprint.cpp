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
    // morphRef (+0x27C) is a SynchSafePointer<Morph>; Object.h keeps it as raw storage until its T is settled.
    Multithreading::SynchSafePointer<Morph>& morph = *reinterpret_cast<Multithreading::SynchSafePointer<Morph>*>(morphRef);
    if (morph.IsValid()) {
        morph.Get()->VisitResources(visitor);
    }
}
