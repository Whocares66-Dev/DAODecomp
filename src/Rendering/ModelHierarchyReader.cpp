#include "GraphicsStructures/ModelHierarchyReader.h"
#include <string>
#include <vector>
#include "Multithreading/SynchSafePointer.h"

// From src/Rendering/0x00576060_GraphicsStructures_ModelHierarchyReader_ModelHierarchyReader.cpp
// FUNCTION: 0x00576060
GraphicsStructures::ModelHierarchyReader::~ModelHierarchyReader()
{
}

// From src/Rendering/0x00596820_GraphicsStructures_ModelHierarchyReader_FinishOwnBlueprint.cpp
// FUNCTION: 0x00596820
bool GraphicsStructures::ModelHierarchyReader::FinishOwnBlueprint()
{
    return FinishBlueprint((char*)this + 0x24);
}
