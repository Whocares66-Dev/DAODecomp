#pragma once
// OC3Ent::Face::FxBonePoseNode: 0x50 bytes. Base FxFaceGraphNode (RTTI:
// FxFaceGraphNode, FxNamedObject, FxObject, FxUseAllocator, FxDataContainer).
// Size: its scalar deleting destructor 0x00A14FC0 frees 0x50, and its creator
// 0x00A15080 allocates push 80 (0x50) before the constructor. Slots (vftable
// 0x00B57914): 0 0x00A15180, 1 0x00A151A0, 2 0x00A14FC0, 3 0x00A15050, 4
// 0x00A14FE0, 5 0x00A151C0, 6 0x00A14750. Slot 2 is the scalar deleting
// destructor; slot 4 (FxFaceGraphNode's pure slot) is implemented here. The
// creator 0x00A15080 calls the constructor 0x00A14F70: it calls
// FxFaceGraphNode::FxFaceGraphNode (0x00A14790), stores the vftable, zeroes
// +0x44..+0x4C and sets the inherited byte at +0x34 to 0. Destructor body
// 0x00A14EC0 destroys the +0x44 array with 0x00A14C00: 0x30-byte elements
// through the virtual deleting destructor (FxBone), then calls
// FxFaceGraphNode's 0x00A14680.
#include "OC3Ent/Face/FxFaceGraphNode.h"
#include "OC3Ent/Face/FxBone.h"

namespace OC3Ent
{
namespace Face
{
class FxBonePoseNode : public FxFaceGraphNode
{
  public:
    static FxObject *CreateObject();               // 0x00A15080
    static FxClass *ConstructClassDesc();          // 0x00A150F0
    virtual void vfunction6(FxFaceGraphNode *dst); // 0x00A151C0
    virtual FxFaceGraphNode *Clone();              // 0x00A14FE0
    FxBonePoseNode();                              // 0x00A14F70
    virtual void Serialize(FxArchive &arc);        // 0x00A15050
    virtual FxClass *vf00();                       // 0x00A15180
    virtual void vf04();                           // 0x00A151A0
    virtual ~FxBonePoseNode();                     // deleting 0x00A14FC0
    FxArray<FxBone> bones;                         // +0x44 (data, capacity, count)
};
} // namespace Face
} // namespace OC3Ent
