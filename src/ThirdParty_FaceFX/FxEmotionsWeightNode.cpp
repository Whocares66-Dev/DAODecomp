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
FxClass *CreateFxEmotionsWeightNodeClass();

// FUNCTION: 0x00A180B0
void FxEmotionsWeightNode::Serialize(FxArchive &arc)
{
    FxGenericTargetNode::Serialize(arc);
    arc.FUN_00A0F520("FxEmotionsWeightNode", 0, 0);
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
    mesh.FUN_00A13350(FxString("FaceM1", -1));
    FUN_00A14770(mesh);
    FxFaceGraphNodeUserProperty material(3);
    {
        FxName name("Material parameter name");
        material.SetName(name);
    }
    material.FUN_00A13350(FxString("mml_fEmotionsMapWeight", -1));
    FUN_00A14770(material);
    FxFaceGraphNodeUserProperty index(0);
    {
        FxName name("Material parameter index");
        index.SetName(name);
    }
    index.FUN_00A132F0(-1);
    FUN_00A14770(index);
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
FxClass *CreateFxEmotionsWeightNodeClass()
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
        g_fxEmotionsWeightNodeClass = type = CreateFxEmotionsWeightNodeClass();
    return type;
}

// FUNCTION: 0x00A184B0
void FxEmotionsWeightNode::vf04()
{
    FxClass *type = g_fxEmotionsWeightNodeClass;
    if (!type)
        g_fxEmotionsWeightNodeClass = type = CreateFxEmotionsWeightNodeClass();
    type->GetCurrentVersion();
}

// Slot 5: the exe shares this body with identical code (0x00A180A0, FxMorphTargetNode::vfunction6).
void FxEmotionsWeightNode::vfunction6(FxFaceGraphNode *dst)
{
    FxGenericTargetNode::vfunction6(dst);
}

} // namespace Face
} // namespace OC3Ent
