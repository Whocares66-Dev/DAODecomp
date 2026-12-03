#pragma once
// OC3Ent::Face::FxCurrentTimeNode: 0x44 bytes. Base FxFaceGraphNode (RTTI:
// FxFaceGraphNode, FxNamedObject, FxObject, FxUseAllocator, FxDataContainer).
// Size: its scalar deleting destructor 0x00A18660 frees 0x44, and its creator
// 0x00A18570 allocates push 0x44 before the constructor. Slots (vftable
// 0x00B57B5C): 0 0x00A18690, 1 0x00A186B0, 2 0x00A18660, 3 0x00A18550, 4
// 0x00A184D0, 5 0x00A15420, 6 0x0091FC50. Slot 2 is the scalar deleting
// destructor; slot 4 (FxFaceGraphNode's pure slot) is implemented here. The
// constructor is inlined into the creators 0x00A18570 and 0x00A184D0:
// FxFaceGraphNode::FxFaceGraphNode (0x00A14790) and the vftable store: no
// member of its own.
#include "OC3Ent/Face/FxFaceGraphNode.h"

namespace OC3Ent
{
namespace Face
{
class FxCurrentTimeNode : public FxFaceGraphNode
{
  public:
    static FxClass *ConstructClassDesc();               // 0x00A185D0
    static FxObject *Create();                          // 0x00A18570
    virtual void vfunction6(FxFaceGraphNode *dst);      // 0x00A15420
    virtual bool vf18(const FxFaceGraphNodeLink &link); // 0x0091FC50
    virtual FxFaceGraphNode *Clone();                   // 0x00A184D0
    FxCurrentTimeNode()
    {
    }
    virtual void Serialize(FxArchive &arc); // 0x00A18550
    virtual FxClass *vf00();                // 0x00A18690
    virtual void vf04();                    // 0x00A186B0
    virtual ~FxCurrentTimeNode()
    {
    } // deleting 0x00A18660
};
} // namespace Face
} // namespace OC3Ent
