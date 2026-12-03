#include "GraphicsStructures/ModelNodeRecord.h"
#include "Math/VectorUA4f.h" // verified class header (tools/adopt.py)
#include <string>

// From
// src/Rendering/0x0058C230_GraphicsStructures_ModelNodeRecord_ModelNodeRecord_constGraphicsStructures_Model.cpp
// FUNCTION: 0x0058C230
GraphicsStructures::ModelNodeRecord::ModelNodeRecord(const GraphicsStructures::ModelNodeRecord &other)
    : unk0(other.unk0), unk4(other.unk4), name(other.name), unk24(other.unk24), vec(other.vec)
{
}
