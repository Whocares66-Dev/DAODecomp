#include "GraphicsStructures/ModelNodeRecord.h"
#include "Math/VectorUA4f.h" // verified class header (tools/adopt.py)
#include <string>

// From
// src/Rendering/0x0058C230_GraphicsStructures_ModelNodeRecord_ModelNodeRecord_constGraphicsStructures_Model.cpp
// FUNCTION: 0x0058C230
GraphicsStructures::ModelNodeRecord::ModelNodeRecord(const GraphicsStructures::ModelNodeRecord &other)
    : nodeKind(other.nodeKind), nodeFlags(other.nodeFlags), name(other.name), nodeIndex(other.nodeIndex), vec(other.vec)
{
}
