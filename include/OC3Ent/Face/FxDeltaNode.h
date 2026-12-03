#pragma once
// OC3Ent::Face::FxDeltaNode: 0x44 bytes. Base FxFaceGraphNode (RTTI:
// FxFaceGraphNode, FxNamedObject, FxObject, FxUseAllocator, FxDataContainer).
// Size: its scalar deleting destructor 0x00A17B30 frees 0x44, and its creator
// 0x00A17A40 allocates push 0x44 before the constructor. Slots (vftable
// 0x00B57A20): 0 0x00A17BC0, 1 0x00A17BE0, 2 0x00A17B30, 3 0x00A17A20, 4
// 0x00A179A0, 5 0x00A15420, 6 0x00A17B60. Slot 2 is the scalar deleting
// destructor; slot 4 (FxFaceGraphNode's pure slot) is implemented here. The
// constructor is inlined into the creators 0x00A17A40 (allocates 0x44) and
// 0x00A179A0: FxFaceGraphNode::FxFaceGraphNode (0x00A14790) and the vftable
// store: no member of its own.
#include "OC3Ent/Face/FxFaceGraphNode.h"

namespace OC3Ent
{
namespace Face
{
class FxDeltaNode : public FxFaceGraphNode
{
  public:
    static FxClass *ConstructClassDesc();               // 0x00A17AA0
    static FxObject *Create();                          // 0x00A17A40
    virtual void vfunction6(FxFaceGraphNode *dst);      // 0x00A15420
    virtual bool vf18(const FxFaceGraphNodeLink &link); // 0x00A17B60
    virtual FxFaceGraphNode *Clone();                   // 0x00A179A0
    FxDeltaNode()
    {
    }
    virtual void Serialize(FxArchive &arc); // 0x00A17A20
    virtual FxClass *vf00();                // 0x00A17BC0
    virtual void vf04();                    // 0x00A17BE0
    virtual ~FxDeltaNode()
    {
    } // deleting 0x00A17B30
};
} // namespace Face
} // namespace OC3Ent
