#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxGenericTargetNode.h"

namespace OC3Ent
{
namespace Face
{

extern FxClass *DAT_00C4BDB0;
FxClass *CreateFxFaceGraphNodeClass();

FxClass *DAT_00C4BDC0;
FxClass *CreateFxGenericTargetNodeClass();

// FUNCTION: 0x00A15440
void FxGenericTargetNode::Serialize(FxArchive &arc)
{
    FxFaceGraphNode::Serialize(arc);
    arc.FUN_00A0F520("FxGenericTargetNode", 0, 0);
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
FxClass *CreateFxGenericTargetNodeClass()
{
    return new FxClass("FxGenericTargetNode", 0,
                       DAT_00C4BDB0 ? DAT_00C4BDB0 : (DAT_00C4BDB0 = CreateFxFaceGraphNodeClass()),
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
    FxClass *type = DAT_00C4BDC0;
    if (!type)
        DAT_00C4BDC0 = type = CreateFxGenericTargetNodeClass();
    return type;
}

// FUNCTION: 0x00A15670
void FxGenericTargetNode::vf04()
{
    FxClass *type = DAT_00C4BDC0;
    if (!type)
        DAT_00C4BDC0 = type = CreateFxGenericTargetNodeClass();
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
