#pragma once
#include "OC3Ent/Face/FxDataContainer.h"
#include "OC3Ent/Face/FxName.h"
// OC3Ent::Face::FxFaceGraphNodeLink: 0x24 bytes. Base FxObject only (RTTI
// hierarchy: FxObject, FxUseAllocator, FxDataContainer). Size: the scalar
// deleting destructor 0x00A13190 frees 0x24; FxFaceGraphNode's +0x1C array
// destroys 0x24-byte elements through slot 2.
// Slots (vftable 0x00B57864): 0 0x00A132B0, 1 0x00A132D0, 2 0x00A13190 (scalar
// deleting destructor), 3 0x00A13080. Members from the copy constructor
// 0x00A12F50 and destructor 0x00A12FF0: +4 a dword, +8 an FxName (copied by
// 0x00A08BC0, destroyed by FxName::~FxName 0x00A09A90), +0xC a dword, +0x10 an
// FxName, +0x14 a dword, +0x18 an array of 4-byte elements (copy 0x00A12EE0;
// freed as (data, capacity*4)).
#include "OC3Ent/Face/FxObject.h"
#include "OC3Ent/Face/FxArray.h"

namespace OC3Ent
{
namespace Face
{
class FxFaceGraphNode;

struct FxLinkFnParameters
{
    static FxArchive &Serialize(FxArchive &archive, FxArray<float> &parameters); // 0x00A118E0
};

class FxFaceGraphNodeLink : public FxObject, public FxDataContainer
{
  public:
    static FxObject *CreateObject();                  // 0x00A131B0
    static FxClass *ConstructClassDesc();             // 0x00A13220
    void SetNode(FxFaceGraphNode *node);              // 0x00A12EB0
    virtual void Serialize(FxArchive &arc);           // 0x00A13080
    virtual FxClass *vf00();                          // 0x00A132B0
    virtual void vf04();                              // 0x00A132D0
    FxFaceGraphNodeLink();                            // 0x00A13100
    FxFaceGraphNodeLink(const FxFaceGraphNodeLink &); // 0x00A12F50
    virtual ~FxFaceGraphNodeLink();                   // 0x00A12FF0 (body), deleting 0x00A13190

    FxName nameA;            // +0x8 an FxName
    FxFaceGraphNode *node;   // +0xC
    FxName nameB;            // +0x10 an FxName
    unsigned int linkFnType; // +0x14
    FxArray<float> list;     // +0x18 (data, capacity, count); 4-byte elements
};
} // namespace Face
} // namespace OC3Ent
