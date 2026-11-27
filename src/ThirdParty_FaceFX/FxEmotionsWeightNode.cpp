#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxEmotionsWeightNode.h"

namespace OC3Ent {
namespace Face {

extern FxClass* DAT_00C4BDC0;
FxClass* CreateFxGenericTargetNodeClass();
FxObject* FUN_00A18390();

extern FxClass* DAT_00C4BDDC;
FxClass* CreateFxEmotionsWeightNodeClass();

// FUNCTION: 0x00A180B0
void FxEmotionsWeightNode::Serialize(FxArchive& arc)
{
    FxGenericTargetNode::Serialize(arc);
    arc.FUN_00A0F520("FxEmotionsWeightNode", 0, 0);
}

// FUNCTION: 0x00A18320
FxFaceGraphNode* FxEmotionsWeightNode::Clone()
{
    FxFaceGraphNode* node = new FxEmotionsWeightNode;
    vfunction6(node);
    return node;
}

// FUNCTION: 0x00A18390
FxObject* FUN_00A18390()
{
    return new FxEmotionsWeightNode;
}

// FUNCTION: 0x00A18400
FxClass* CreateFxEmotionsWeightNodeClass()
{
    return new FxClass("FxEmotionsWeightNode", 0,
        DAT_00C4BDC0 ? DAT_00C4BDC0 : (DAT_00C4BDC0 = CreateFxGenericTargetNodeClass()),
        sizeof(FxEmotionsWeightNode), FUN_00A18390);
}

// FUNCTION: 0x00A18490
FxClass* FxEmotionsWeightNode::vf00()
{
    FxClass* type = DAT_00C4BDDC;
    if (!type)
        DAT_00C4BDDC = type = CreateFxEmotionsWeightNodeClass();
    return type;
}

}
}
