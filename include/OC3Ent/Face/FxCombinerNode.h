#pragma once
// OC3Ent::Face::FxCombinerNode: 0x44 bytes. Base FxFaceGraphNode (RTTI:
// FxFaceGraphNode, FxNamedObject, FxObject, FxUseAllocator, FxDataContainer).
// Size: its scalar deleting destructor 0x00A153B0 frees 0x44, and its creator
// 0x00A15220 allocates push 0x44 before the constructor. Slots (vftable
// 0x00B57948): 0 0x00A153E0, 1 0x00A15400, 2 0x00A153B0, 3 0x00A152A0, 4
// 0x00A15220, 5 0x00A15420, 6 0x00A14750. Slot 2 is the scalar deleting
// destructor; slot 4 (FxFaceGraphNode's pure slot) is implemented here. The
// constructor is inlined into the creators 0x00A15220 and 0x00A152C0 (each
// allocates push 0x44): it calls FxFaceGraphNode::FxFaceGraphNode (0x00A14790)
// and stores the vftable: no member of its own.
#include "OC3Ent/Face/FxFaceGraphNode.h"

namespace OC3Ent
{
namespace Face
{
class FxCombinerNode : public FxFaceGraphNode
{
  public:
    static FxClass *ConstructClassDesc(); // 0x00A15320
    static FxObject *Create();            // 0x00A152C0
    virtual FxFaceGraphNode *Clone();     // 0x00A15220
    FxCombinerNode()
    {
    }
    virtual void Serialize(FxArchive &arc); // 0x00A152A0
    virtual FxClass *vf00();                // 0x00A153E0
    virtual void vf04();                    // 0x00A15400
    virtual ~FxCombinerNode()
    {
    } // deleting 0x00A153B0
    virtual void vfunction6(FxFaceGraphNode *dst); // 0x00A15420 (slot 5)
};
} // namespace Face
} // namespace OC3Ent
