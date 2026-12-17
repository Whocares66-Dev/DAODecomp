#pragma once
// OC3Ent::Face::FxMorphTargetNode: 0x44 bytes. Base FxGenericTargetNode (RTTI:
// FxGenericTargetNode, FxFaceGraphNode, FxNamedObject, FxObject,
// FxUseAllocator, FxDataContainer). Size: its scalar deleting destructor
// 0x00A17DD0 frees 0x44, and its creator 0x00A17F60 allocates push 68 (0x44)
// before the constructor. Slots (vftable 0x00B57A70): 0 0x00A18060, 1
// 0x00A18080, 2 0x00A17DD0, 3 0x00A17DB0, 4 0x00A17EF0, 5 0x00A180A0, 6
// 0x00A14750. Slot 2 is the scalar deleting destructor; slot 4
// (FxFaceGraphNode's pure slot) is implemented here. The creator 0x00A17F60
// calls the constructor 0x00A17E00: FxGenericTargetNode::FxGenericTargetNode
// (0x00A15460), the vftable, +0x34 = 1: no member of its own.
#include "OC3Ent/Face/FxGenericTargetNode.h"

namespace OC3Ent
{
namespace Face
{
class FxMorphTargetNode : public FxGenericTargetNode
{
  public:
    static FxObject *CreateObject();        // 0x00A17F60
    static FxClass *ConstructClassDesc();   // 0x00A17FD0
    virtual FxFaceGraphNode *Clone();       // 0x00A17EF0
    FxMorphTargetNode();                    // 0x00A17E00
    virtual void Serialize(FxArchive &arc); // 0x00A17DB0
    virtual FxClass *vf00();                // 0x00A18060
    virtual void vf04();                    // 0x00A18080
    virtual ~FxMorphTargetNode()
    {
    } // deleting 0x00A17DD0
    virtual void vfunction6(FxFaceGraphNode *dst); // 0x00A180A0 (slot 5)
};
} // namespace Face
} // namespace OC3Ent
