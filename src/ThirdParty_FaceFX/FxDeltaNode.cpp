#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxDeltaNode.h"

namespace OC3Ent {
namespace Face {

extern FxClass* DAT_00C4BDB0;
FxClass* CreateFxFaceGraphNodeClass();

extern FxClass* DAT_00C4BDD0;
FxClass* CreateFxDeltaNodeClass();

// FUNCTION: 0x00A179A0
FxFaceGraphNode* FxDeltaNode::Clone()
{
    FxFaceGraphNode* node = new FxDeltaNode;
    vfunction6(node);
    return node;
}

// FUNCTION: 0x00A17A20
void FxDeltaNode::Serialize(FxArchive& arc)
{
    FxFaceGraphNode::Serialize(arc);
    arc.FUN_00A0F520("FxDeltaNode", 0, 0);
}

// FUNCTION: 0x00A17A40
FxObject* FxDeltaNode::Create()
{
    return new FxDeltaNode;
}

// FUNCTION: 0x00A17AA0
FxClass* CreateFxDeltaNodeClass()
{
    return new FxClass("FxDeltaNode", 0,
        DAT_00C4BDB0 ? DAT_00C4BDB0 : (DAT_00C4BDB0 = CreateFxFaceGraphNodeClass()),
        sizeof(FxDeltaNode), FxDeltaNode::Create);
}

}
}
