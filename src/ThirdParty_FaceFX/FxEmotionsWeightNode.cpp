#include "PCH/FaceFXPCH.h"
#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxEmotionsWeightNode.h"

namespace OC3Ent
{
namespace Face
{

extern FxClass *g_fxGenericTargetNodeClass;
FxObject *FUN_00A18390();

FxClass *g_fxEmotionsWeightNodeClass;

// FUNCTION: 0x00A180B0
void FxEmotionsWeightNode::Serialize(FxArchive &arc)
{
    FxGenericTargetNode::Serialize(arc);
    arc.SerializeClassVersion("FxEmotionsWeightNode", 0, 0);
}

// FUNCTION: 0x00A18100
FxEmotionsWeightNode::FxEmotionsWeightNode()
{
    flag34 = 1;
    FxFaceGraphNodeUserProperty mesh(3);
    {
        FxName name("Mesh node name");
        mesh.SetName(name);
    }
    mesh.SetStringProperty(FxString("FaceM1", -1));
    AddUserProperty(mesh);
    FxFaceGraphNodeUserProperty material(3);
    {
        FxName name("Material parameter name");
        material.SetName(name);
    }
    material.SetStringProperty(FxString("mml_fEmotionsMapWeight", -1));
    AddUserProperty(material);
    FxFaceGraphNodeUserProperty index(0);
    {
        FxName name("Material parameter index");
        index.SetName(name);
    }
    index.SetIntegerProperty(-1);
    AddUserProperty(index);
}

// FUNCTION: 0x00A18320
FxFaceGraphNode *FxEmotionsWeightNode::Clone()
{
    FxFaceGraphNode *node = new FxEmotionsWeightNode;
    vfunction6(node);
    return node;
}

// FUNCTION: 0x00A18390
FxObject *FUN_00A18390()
{
    return new FxEmotionsWeightNode;
}

// FUNCTION: 0x00A18400
FxClass *FxEmotionsWeightNode::ConstructClassDesc()
{
    return new FxClass("FxEmotionsWeightNode", 0,
                       g_fxGenericTargetNodeClass
                           ? g_fxGenericTargetNodeClass
                           : (g_fxGenericTargetNodeClass = FxGenericTargetNode::ConstructClassDesc()),
                       sizeof(FxEmotionsWeightNode), FUN_00A18390);
}

// FUNCTION: 0x00A18490
FxClass *FxEmotionsWeightNode::vf00()
{
    FxClass *type = g_fxEmotionsWeightNodeClass;
    if (!type)
        g_fxEmotionsWeightNodeClass = type = FxEmotionsWeightNode::ConstructClassDesc();
    return type;
}

// FUNCTION: 0x00A184B0
void FxEmotionsWeightNode::vf04()
{
    FxClass *type = g_fxEmotionsWeightNodeClass;
    if (!type)
        g_fxEmotionsWeightNodeClass = type = FxEmotionsWeightNode::ConstructClassDesc();
    type->GetCurrentVersion();
}

// Slot 5: the exe shares this body with identical code (0x00A180A0, FxMorphTargetNode::vfunction6).
void FxEmotionsWeightNode::vfunction6(FxFaceGraphNode *dst)
{
    FxGenericTargetNode::vfunction6(dst);
}

} // namespace Face
} // namespace OC3Ent
