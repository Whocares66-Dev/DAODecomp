#include "PCH/FaceFXPCH.h"
#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxCombinerNode.h"

namespace OC3Ent
{
namespace Face
{

extern FxClass *g_fxFaceGraphNodeClass;

FxClass *g_fxCombinerNodeClass;

// FUNCTION: 0x00A15220
FxFaceGraphNode *FxCombinerNode::Clone()
{
    FxFaceGraphNode *node = new FxCombinerNode;
    vfunction6(node);
    return node;
}

// FUNCTION: 0x00A152A0
void FxCombinerNode::Serialize(FxArchive &arc)
{
    FxFaceGraphNode::Serialize(arc);
    arc.SerializeClassVersion("FxCombinerNode", 0, 0);
}

// FUNCTION: 0x00A152C0
FxObject *FxCombinerNode::Create()
{
    return new FxCombinerNode;
}

// FUNCTION: 0x00A15320
FxClass *FxCombinerNode::ConstructClassDesc()
{
    return new FxClass("FxCombinerNode", 0,
                       g_fxFaceGraphNodeClass ? g_fxFaceGraphNodeClass
                                              : (g_fxFaceGraphNodeClass = FxFaceGraphNode::ConstructClassDesc()),
                       sizeof(FxCombinerNode), FxCombinerNode::Create);
}

// FUNCTION: 0x00A153E0
FxClass *FxCombinerNode::vf00()
{
    FxClass *type = g_fxCombinerNodeClass;
    if (!type)
        g_fxCombinerNodeClass = type = FxCombinerNode::ConstructClassDesc();
    return type;
}

// FUNCTION: 0x00A15400
void FxCombinerNode::vf04()
{
    FxClass *type = g_fxCombinerNodeClass;
    if (!type)
        g_fxCombinerNodeClass = type = FxCombinerNode::ConstructClassDesc();
    type->GetCurrentVersion();
}

// FUNCTION: 0x00A15420
void FxCombinerNode::vfunction6(FxFaceGraphNode *dst)
{
    if (dst)
        FxFaceGraphNode::vfunction6(dst);
}

} // namespace Face
} // namespace OC3Ent
