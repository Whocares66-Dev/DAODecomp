#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxBonePoseNode.h"
#include "OC3Ent/Face/FxClass.h"

namespace OC3Ent
{
namespace Face
{

FxClass *FUN_00A150F0();

extern FxClass *g_fxFaceGraphNodeClass;
FxObject *FUN_00A15080();

FxClass *g_fxBonePoseNodeClass;
FxClass *CreateFxBonePoseNodeClass();

// FUNCTION: 0x00A14EC0
FxBonePoseNode::~FxBonePoseNode()
{
}

static inline void SwapBonePtr(FxBone *&a, FxBone *&b)
{
    FxBone *tmp = a;
    a = b;
    b = tmp;
}

static inline void SwapBonePoseUint(unsigned &a, unsigned &b)
{
    unsigned tmp = a;
    a = b;
    b = tmp;
}

// FUNCTION: 0x00A14F20
template <> FxArray<FxBone> &FxArray<FxBone>::operator=(const FxArray &other)
{
    FxArray temporary(other);
    SwapBonePtr(data, temporary.data);
    SwapBonePoseUint(capacity, temporary.capacity);
    SwapBonePoseUint(count, temporary.count);
    return *this;
}

// FUNCTION: 0x00A14F70
FxBonePoseNode::FxBonePoseNode() : bones(0)
{
    flag34 = 0;
}

// FUNCTION: 0x00A14FC0 OC3Ent::Face::FxBonePoseNode::`scalar deleting destructor'

// FUNCTION: 0x00A14FE0
FxFaceGraphNode *FxBonePoseNode::Clone()
{
    FxFaceGraphNode *node = new FxBonePoseNode;
    vfunction6(node);
    return node;
}

// FUNCTION: 0x00A15050
void FxBonePoseNode::Serialize(FxArchive &arc)
{
    FxFaceGraphNode::Serialize(arc);
    arc.SerializeClassVersion("FxBonePoseNode", 0, 0);
    bones.Serialize(arc);
}

// FUNCTION: 0x00A15080
FxObject *FUN_00A15080()
{
    return new FxBonePoseNode;
}

// FUNCTION: 0x00A150F0
FxClass *FUN_00A150F0()
{
    return new FxClass("FxBonePoseNode", 0,
                       g_fxFaceGraphNodeClass ? g_fxFaceGraphNodeClass
                                              : (g_fxFaceGraphNodeClass = FxFaceGraphNode::ConstructClassDesc()),
                       sizeof(FxBonePoseNode), FUN_00A15080);
}

// FUNCTION: 0x00A15180
FxClass *FxBonePoseNode::vf00()
{
    FxClass *type = g_fxBonePoseNodeClass;
    if (!type)
        g_fxBonePoseNodeClass = type = FUN_00A150F0();
    return type;
}

// FUNCTION: 0x00A151A0
void FxBonePoseNode::vf04()
{
    FxClass *type = g_fxBonePoseNodeClass;
    if (!type)
        g_fxBonePoseNodeClass = type = FUN_00A150F0();
    type->GetCurrentVersion();
}

// FUNCTION: 0x00A151C0
void FxBonePoseNode::vfunction6(FxFaceGraphNode *node)
{
    if (node)
    {
        FxFaceGraphNode::vfunction6(node);
        if (!g_fxBonePoseNodeClass)
            g_fxBonePoseNodeClass = FUN_00A150F0();
        FxClass *type = g_fxBonePoseNodeClass;
        FxClass *actual = node->vf00();
        if (actual && actual->IsKindOf(type))
            static_cast<FxBonePoseNode *>(node)->bones = bones;
    }
}

} // namespace Face
} // namespace OC3Ent
