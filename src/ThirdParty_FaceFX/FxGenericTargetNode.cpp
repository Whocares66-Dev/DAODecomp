#include "PCH/FaceFXPCH.h"
#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxGenericTargetNode.h"

namespace OC3Ent
{
namespace Face
{

extern FxClass *g_fxFaceGraphNodeClass;

FxClass *g_fxGenericTargetNodeClass;

// FUNCTION: 0x00A15440
void FxGenericTargetNode::Serialize(FxArchive &arc)
{
    FxFaceGraphNode::Serialize(arc);
    arc.SerializeClassVersion("FxGenericTargetNode", 0, 0);
}

// FUNCTION: 0x00A15460
inline FxGenericTargetNode::FxGenericTargetNode()
{
    flag34 = 0;
}

// FUNCTION: 0x00A15480
FxGenericTargetNode::~FxGenericTargetNode()
{
}

// FUNCTION: 0x00A15490
FxObject *FxGenericTargetNode::Create()
{
    return new FxGenericTargetNode;
}

// FUNCTION: 0x00A15510
FxClass *FxGenericTargetNode::ConstructClassDesc()
{
    return new FxClass("FxGenericTargetNode", 0,
                       g_fxFaceGraphNodeClass ? g_fxFaceGraphNodeClass
                                              : (g_fxFaceGraphNodeClass = FxFaceGraphNode::ConstructClassDesc()),
                       sizeof(FxGenericTargetNode), FxGenericTargetNode::Create);
}

// FUNCTION: 0x00A155A0
FxFaceGraphNode *FxGenericTargetNode::Clone()
{
    FxFaceGraphNode *node = new FxGenericTargetNode;
    vfunction6(node);
    return node;
}

// FUNCTION: 0x00A15650
FxClass *FxGenericTargetNode::vf00()
{
    FxClass *type = g_fxGenericTargetNodeClass;
    if (!type)
        g_fxGenericTargetNodeClass = type = FxGenericTargetNode::ConstructClassDesc();
    return type;
}

// FUNCTION: 0x00A15670
void FxGenericTargetNode::vf04()
{
    FxClass *type = g_fxGenericTargetNodeClass;
    if (!type)
        g_fxGenericTargetNodeClass = type = FxGenericTargetNode::ConstructClassDesc();
    type->GetCurrentVersion();
}

// Slot 5: the exe shares this body with identical code (0x00A15420, FxCombinerNode::vfunction6).
void FxGenericTargetNode::vfunction6(FxFaceGraphNode *dst)
{
    if (dst)
        FxFaceGraphNode::vfunction6(dst);
}

} // namespace Face
} // namespace OC3Ent
