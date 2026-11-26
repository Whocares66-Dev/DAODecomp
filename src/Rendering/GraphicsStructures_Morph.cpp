#include "GraphicsStructures/Morph.h"

template <>
StringMap<GraphicsStructures::Morph::NodeInfo>::Map::iterator
StringMap<GraphicsStructures::Morph::NodeInfo>::Map::_Mybase::lower_bound(const std::wstring&);

// From src/Rendering/0x0056EB00_GraphicsStructures_Morph_Morph.cpp
// FUNCTION: 0x0056EB00
GraphicsStructures::Morph::Morph(void* manager)
    : name()
    , nodes(NodeInfo())
    , manager(manager)
    , unk90(0)
    , unkA0(0)
    , targets(std::pair<Multithreading::SynchSafePointer<void>, StringMap<int> >())
{
}

// From src/Rendering/0x00571B30_GraphicsStructures_Morph_HasNode.cpp
// FUNCTION: 0x00571B30
bool GraphicsStructures::Morph::HasNode(const std::wstring* name)
{
    return nodes.HasKey(*name);
}
