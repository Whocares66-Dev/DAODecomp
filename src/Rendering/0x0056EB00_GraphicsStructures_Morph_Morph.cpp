#include "GraphicsStructures/Morph.h"

// FUNCTION: 0x0056EB00
GraphicsStructures::Morph::Morph(void* manager)
    : name(), nodes(NodeInfo()), manager(manager), unk90(0), unkA0(0),
      targets(std::pair<Multithreading::SynchSafePointer<void>, StringMap<int> >())
{
}
