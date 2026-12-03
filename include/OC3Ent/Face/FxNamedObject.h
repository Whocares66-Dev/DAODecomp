#pragma once
// OC3Ent::Face::FxNamedObject: an FxObject with a name; 8 bytes (FxAnimSet's
// own FxName sits at +8). The constructors (0x00A12B60 from NullName,
// 0x00A12C30 from a name, 0x00A12BC0 copy) and the destructor body 0x00A12C90
// construct and destroy an FxName at +4.
#include "OC3Ent/Face/FxObject.h"
#include "OC3Ent/Face/FxName.h"

namespace OC3Ent
{
namespace Face
{
class FxNamedObject : public FxObject
{
  public:
    FxNamedObject();                                      // 0x00A12B60
    static FxClass *ConstructClassDesc();                 // 0x00A12DC0
    FxNamedObject(const FxNamedObject &other);            // 0x00A12BC0
    FxNamedObject &operator=(const FxNamedObject &other); // 0x00A12CF0
    FxNamedObject(const FxName &name);                    // 0x00A12C30
    virtual FxClass *vf00();                              // 0x00A12E70
    virtual void vf04();                                  // 0x00A12E90
    virtual ~FxNamedObject();                             // body 0x00A12C90, deleting 0x00A12E50
    virtual void Serialize(FxArchive &arc);               // 0x00A12D20
    void SetName(const FxName &name);                     // 0x00A12D10 (add ecx, 4; jmp
                                                          // FxName::operator= 0x00A099C0)

    FxName name; // +0x4
};
} // namespace Face
} // namespace OC3Ent

typedef char FxNamedObject_size[sizeof(OC3Ent::Face::FxNamedObject) == 8 ? 1 : -1];
