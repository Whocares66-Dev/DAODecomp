#include "PCH/FaceFXPCH.h"
#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxCurrentTimeNode.h"

namespace OC3Ent
{
namespace Face
{

extern FxClass *g_fxFaceGraphNodeClass;

FxClass *g_fxCurrentTimeNodeClass;

// FUNCTION: 0x00A184D0
FxFaceGraphNode *FxCurrentTimeNode::Clone()
{
    FxFaceGraphNode *node = new FxCurrentTimeNode;
    vfunction6(node);
    return node;
}

// FUNCTION: 0x00A18550
void FxCurrentTimeNode::Serialize(FxArchive &arc)
{
    FxFaceGraphNode::Serialize(arc);
    arc.SerializeClassVersion("FxCurrentTimeNode", 0, 0);
}

// FUNCTION: 0x00A18570
FxObject *FxCurrentTimeNode::Create()
{
    return new FxCurrentTimeNode;
}

// FUNCTION: 0x00A185D0
FxClass *FxCurrentTimeNode::ConstructClassDesc()
{
    return new FxClass("FxCurrentTimeNode", 0,
                       g_fxFaceGraphNodeClass ? g_fxFaceGraphNodeClass
                                              : (g_fxFaceGraphNodeClass = FxFaceGraphNode::ConstructClassDesc()),
                       sizeof(FxCurrentTimeNode), FxCurrentTimeNode::Create);
}

// FUNCTION: 0x00A18690
FxClass *FxCurrentTimeNode::vf00()
{
    FxClass *type = g_fxCurrentTimeNodeClass;
    if (!type)
        g_fxCurrentTimeNodeClass = type = FxCurrentTimeNode::ConstructClassDesc();
    return type;
}

// FUNCTION: 0x00A186B0
void FxCurrentTimeNode::vf04()
{
    FxClass *type = g_fxCurrentTimeNodeClass;
    if (!type)
        g_fxCurrentTimeNodeClass = type = FxCurrentTimeNode::ConstructClassDesc();
    type->GetCurrentVersion();
}

// Slots 5 and 6: the exe shares these bodies with identical code (0x00A15420, FxCombinerNode::vfunction6; 0x0091FC50,
// a one-argument `return false`).
void FxCurrentTimeNode::vfunction6(FxFaceGraphNode *dst)
{
    if (dst)
        FxFaceGraphNode::vfunction6(dst);
}

bool FxCurrentTimeNode::vf18(const FxFaceGraphNodeLink &)
{
    return false;
}

} // namespace Face
} // namespace OC3Ent
