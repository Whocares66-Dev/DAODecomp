#include "PCH/FaceFXPCH.h"
#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxMorphTargetNode.h"

namespace OC3Ent
{
namespace Face
{

extern FxClass *g_fxGenericTargetNodeClass;
FxObject *FUN_00A17F60();

FxClass *g_fxMorphTargetNodeClass;

// FUNCTION: 0x00A17DB0
void FxMorphTargetNode::Serialize(FxArchive &arc)
{
    FxGenericTargetNode::Serialize(arc);
    arc.SerializeClassVersion("FxMorphTargetNode", 0, 0);
}

// FUNCTION: 0x00A17E00
FxMorphTargetNode::FxMorphTargetNode()
{
    flag34 = 1;
    FxFaceGraphNodeUserProperty property(3);
    {
        FxName name("Morph Target Name");
        property.SetName(name);
    }
    property.SetStringProperty(FxString("Target", -1));
    AddUserProperty(property);
}

// FUNCTION: 0x00A17EF0
FxFaceGraphNode *FxMorphTargetNode::Clone()
{
    FxFaceGraphNode *node = new FxMorphTargetNode;
    vfunction6(node);
    return node;
}

// FUNCTION: 0x00A17F60
FxObject *FUN_00A17F60()
{
    return new FxMorphTargetNode;
}

// FUNCTION: 0x00A17FD0
FxClass *FxMorphTargetNode::ConstructClassDesc()
{
    return new FxClass("FxMorphTargetNode", 0,
                       g_fxGenericTargetNodeClass
                           ? g_fxGenericTargetNodeClass
                           : (g_fxGenericTargetNodeClass = FxGenericTargetNode::ConstructClassDesc()),
                       sizeof(FxMorphTargetNode), FUN_00A17F60);
}

// FUNCTION: 0x00A18060
FxClass *FxMorphTargetNode::vf00()
{
    FxClass *type = g_fxMorphTargetNodeClass;
    if (!type)
        g_fxMorphTargetNodeClass = type = FxMorphTargetNode::ConstructClassDesc();
    return type;
}

// FUNCTION: 0x00A18080
void FxMorphTargetNode::vf04()
{
    FxClass *type = g_fxMorphTargetNodeClass;
    if (!type)
        g_fxMorphTargetNodeClass = type = FxMorphTargetNode::ConstructClassDesc();
    type->GetCurrentVersion();
}

// FUNCTION: 0x00A180A0
void FxMorphTargetNode::vfunction6(FxFaceGraphNode *dst)
{
    FxGenericTargetNode::vfunction6(dst);
}

} // namespace Face
} // namespace OC3Ent
