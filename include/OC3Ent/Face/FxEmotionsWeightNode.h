#pragma once
// OC3Ent::Face::FxEmotionsWeightNode: 0x44 bytes. Base FxGenericTargetNode
// (RTTI: FxGenericTargetNode, FxFaceGraphNode, FxNamedObject, FxObject,
// FxUseAllocator, FxDataContainer). Size: its scalar deleting destructor
// 0x00A180D0 frees 0x44, and its creator 0x00A18100 allocates push 68 (0x44)
// before the constructor. Slots (vftable 0x00B57ABC): 0 0x00A18490, 1
// 0x00A184B0, 2 0x00A180D0, 3 0x00A180B0, 4 0x00A18320, 5 0x00A180A0, 6
// 0x00A14750. Slot 2 is the scalar deleting destructor; slot 4
// (FxFaceGraphNode's pure slot) is implemented here. The constructor is inlined
// into the creator 0x00A18100: FxGenericTargetNode::FxGenericTargetNode
// (0x00A15460), the vftable, +0x34 = 1: no member of its own.
#include "OC3Ent/Face/FxGenericTargetNode.h"

namespace OC3Ent
{
namespace Face
{
class FxEmotionsWeightNode : public FxGenericTargetNode
{
  public:
    static FxObject *CreateObject();               // 0x00A18390
    static FxClass *ConstructClassDesc();          // 0x00A18400
    virtual void vfunction6(FxFaceGraphNode *dst); // 0x00A180A0
    virtual FxFaceGraphNode *Clone();              // 0x00A18320
    FxEmotionsWeightNode();                        // 0x00A18100
    virtual void Serialize(FxArchive &arc);        // 0x00A180B0
    virtual FxClass *vf00();                       // 0x00A18490
    virtual void vf04();                           // 0x00A184B0
    virtual ~FxEmotionsWeightNode()
    {
    } // deleting 0x00A180D0
};
} // namespace Face
} // namespace OC3Ent
