#pragma once
// OC3Ent::Face::FxGenericTargetNode: 0x44 bytes. Base FxFaceGraphNode (RTTI:
// FxFaceGraphNode, FxNamedObject, FxObject, FxUseAllocator, FxDataContainer).
// Size: its scalar deleting destructor 0x00A15620 frees 0x44.
// Slots (vftable 0x00B57990): 0 0x00A15650, 1 0x00A15670, 2 0x00A15620, 3
// 0x00A15440, 4 0x00A155A0, 5 0x00A15420, 6 0x00A14750. Slot 2 is the scalar
// deleting destructor; slot 4 (FxFaceGraphNode's pure slot) is implemented
// here. Constructors 0x00A15460 and 0x00A15490 call
// FxFaceGraphNode::FxFaceGraphNode (0x00A14790), store the vftable and set the
// inherited byte at +0x34 to 0 (the base sets 1): no member of its own.
#include "OC3Ent/Face/FxFaceGraphNode.h"

namespace OC3Ent
{
namespace Face
{
class FxGenericTargetNode : public FxFaceGraphNode
{
  public:
    static FxObject *Create();                     // 0x00A15490
    static FxClass *ConstructClassDesc();          // 0x00A15510
    virtual void vfunction6(FxFaceGraphNode *dst); // 0x00A15420
    virtual FxFaceGraphNode *Clone();              // 0x00A155A0
    virtual void Serialize(FxArchive &arc);        // 0x00A15440
    virtual FxClass *vf00();                       // 0x00A15650
    virtual void vf04();                           // 0x00A15670
    FxGenericTargetNode();                         // 0x00A15460
    virtual inline ~FxGenericTargetNode();         // deleting 0x00A15620
};
} // namespace Face
} // namespace OC3Ent
