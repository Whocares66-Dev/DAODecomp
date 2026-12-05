#include "PCH/FaceFXPCH.h"
#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxDeltaNode.h"

namespace OC3Ent
{
namespace Face
{

extern FxClass *g_fxFaceGraphNodeClass;

FxClass *g_fxDeltaNodeClass;

// FUNCTION: 0x00A179A0
FxFaceGraphNode *FxDeltaNode::Clone()
{
    FxFaceGraphNode *node = new FxDeltaNode;
    vfunction6(node);
    return node;
}

// FUNCTION: 0x00A17A20
void FxDeltaNode::Serialize(FxArchive &arc)
{
    FxFaceGraphNode::Serialize(arc);
    arc.SerializeClassVersion("FxDeltaNode", 0, 0);
}

// FUNCTION: 0x00A17A40
FxObject *FxDeltaNode::Create()
{
    return new FxDeltaNode;
}

// FUNCTION: 0x00A17AA0
FxClass *FxDeltaNode::ConstructClassDesc()
{
    return new FxClass("FxDeltaNode", 0,
                       g_fxFaceGraphNodeClass ? g_fxFaceGraphNodeClass
                                              : (g_fxFaceGraphNodeClass = FxFaceGraphNode::ConstructClassDesc()),
                       sizeof(FxDeltaNode), FxDeltaNode::Create);
}

// FUNCTION: 0x00A17B60
bool FxDeltaNode::vf18(const FxFaceGraphNodeLink &link)
{
    if (links.count == 0)
    {
        FxFaceGraphNode::vf18(link);
        FxFaceGraphNode *input = links.data->node;
        if (input)
        {
            float range = input->maxVal - input->minVal;
            SetMax(range);
            SetMin(-range);
        }
        return true;
    }
    return false;
}

// FUNCTION: 0x00A17BC0
FxClass *FxDeltaNode::vf00()
{
    FxClass *type = g_fxDeltaNodeClass;
    if (!type)
        g_fxDeltaNodeClass = type = FxDeltaNode::ConstructClassDesc();
    return type;
}

// FUNCTION: 0x00A17BE0
void FxDeltaNode::vf04()
{
    FxClass *type = g_fxDeltaNodeClass;
    if (!type)
        g_fxDeltaNodeClass = type = FxDeltaNode::ConstructClassDesc();
    type->GetCurrentVersion();
}

// Slot 5: the exe shares this body with identical code (0x00A15420, FxCombinerNode::vfunction6).
void FxDeltaNode::vfunction6(FxFaceGraphNode *dst)
{
    if (dst)
        FxFaceGraphNode::vfunction6(dst);
}

} // namespace Face
} // namespace OC3Ent
