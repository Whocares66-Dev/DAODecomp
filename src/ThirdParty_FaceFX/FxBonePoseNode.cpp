#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxBonePoseNode.h"
#include "OC3Ent/Face/FxClass.h"

namespace OC3Ent {
namespace Face {

extern FxClass* DAT_00C4BDB0;
FxClass* CreateFxFaceGraphNodeClass();
FxObject* FUN_00A15080();

extern FxClass* DAT_00C4BDB8;
FxClass* CreateFxBonePoseNodeClass();

// FUNCTION: 0x00A14EC0
FxBonePoseNode::~FxBonePoseNode()
{
}

// FUNCTION: 0x00A14FE0
FxFaceGraphNode* FxBonePoseNode::Clone()
{
    FxFaceGraphNode* node = new FxBonePoseNode;
    vfunction6(node);
    return node;
}

// FUNCTION: 0x00A15050
void FxBonePoseNode::Serialize(FxArchive& arc)
{
    FxFaceGraphNode::Serialize(arc);
    arc.FUN_00A0F520("FxBonePoseNode", 0, 0);
    bones.Serialize(arc);
}

// FUNCTION: 0x00A15080
FxObject* FUN_00A15080()
{
    return new FxBonePoseNode;
}

}
}

