#pragma once
#include "OC3Ent/Face/FxDataContainer.h"
// OC3Ent::Face::FxFaceGraphNode: 0x44 bytes, abstract. Bases FxNamedObject
// (name at +4) (RTTI hierarchy also lists FxObject, FxUseAllocator,
// FxDataContainer: no storage of their own that the offsets below do not
// account for). Size: every concrete node class that adds nothing
// (FxCombinerNode, FxDeltaNode, FxCurrentTimeNode, ...) frees 0x44 from its
// scalar deleting destructor, and the constructor 0x00A14790 writes up to
// +0x40. Slots (vftable 0x00B578D4): 0 0x00A14710, 1 0x00A14730, 2 _purecall
// (the destructor is pure here), 3 0x00A14820, 4 _purecall, 5 0x00A14010, 6
// 0x00A14750. Members from the constructor 0x00A14790 and destructor
// 0x00A14680:
//   +8 an FxName (cleared by 0x00451780), +0xC a byte (0), +0x10 float 0.0,
//   +0x14 float 1.0, +0x18 a dword (0), +0x1C an FxArray of 0x24-byte
//   FxFaceGraphNodeLink (destroy loop 0x00A14080, virtual deleting destructor),
//   +0x28 an FxArray of 4-byte elements (freed as (data, capacity*4); pointee
//   type unproven), +0x34 a byte (1), +0x38 an FxArray of 0x20-byte
//   FxFaceGraphNodeUserProperty (destroy loop 0x00A140E0).
#include "OC3Ent/Face/FxNamedObject.h"
#include "OC3Ent/Face/FxArray.h"
#include "OC3Ent/Face/FxFaceGraphNodeLink.h"
#include "OC3Ent/Face/FxFaceGraphNodeUserProperty.h"

namespace OC3Ent
{
namespace Face
{
class FxFaceGraphNode : public FxNamedObject, public FxDataContainer
{
  public:
    static FxClass *ConstructClassDesc();                              // 0x00A13DB0
    unsigned GetNumUserProperties() const;                             // 0x00875210
    void SetMin(float value);                                          // 0x00A13E40
    void SetMax(float value);                                          // 0x00A13E50
    FxFaceGraphNodeUserProperty &GetUserProperty(unsigned int index);  // 0x00A14000
    unsigned int FindUserProperty(const FxName &name);                 // 0x00A13FA0
    void AddUserProperty(const FxFaceGraphNodeUserProperty &property); // 0x00A14770
    virtual void Serialize(FxArchive &arc);                            // 0x00A14820
    virtual FxClass *vf00();                                           // 0x00A14710
    virtual void vf04();                                               // 0x00A14730
    FxFaceGraphNode();                                                 // 0x00A14790
    virtual ~FxFaceGraphNode() = 0;                                    // body 0x00A14680 (the vftable slot holds
                                                                       // _purecall)
    virtual FxFaceGraphNode *Clone() = 0;
    virtual void vfunction6(FxFaceGraphNode *dst);      // 0x00A14010 (slot 5)
    virtual bool vf18(const FxFaceGraphNodeLink &link); // 0x00A14750 (slot 6)

    char hasBeenVisited;                // +0xC
    float minVal;                       // +0x10 (0.0f)
    float maxVal;                       // +0x14 (1.0f)
    unsigned int inputOp;               // +0x18
    FxArray<FxFaceGraphNodeLink> links; // +0x1C
    FxArray<FxFaceGraphNode *> nodes;   // +0x28 4-byte elements
    char flag34;                        // +0x34 (1)
    char pad_0035[3];
    FxArray<FxFaceGraphNodeUserProperty> userProperties; // +0x38
};
} // namespace Face
} // namespace OC3Ent
