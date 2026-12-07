#pragma once
namespace Graphics { class GraphicsDriver; }
// GraphicsStructures::ObjectNodeWeapontrailBlueprint: an ObjectNodeBlueprint
// (0x130) plus two ints, two wide strings and a flag. Size 0x180:
// ReadWeapontrailBlueprint's operator new takes 0x180 (push 0x180 at
// 0x0058FB07) before the constructor 0x0058C080.
#include "GraphicsStructures/ObjectNodeBlueprint.h"
#include "ECBase/ECString.h"
#include <stddef.h>

namespace GraphicsStructures
{
class ObjectNodeWeapontrailBlueprint : public ObjectNodeBlueprint
{
  public:
    virtual bool IsWeapontrail() // folded return true 0x004137C0
    {
        return true;
    }
    virtual ObjectNodeBlueprint *GetWeapontrailBlueprint() // folded return this 0x0079AF30
    {
        return this;
    }
    ObjectNodeWeapontrailBlueprint();                        // 0x0058C080
    virtual ~ObjectNodeWeapontrailBlueprint();               // 0x0058C0F0 (scalar deleting
                                                             // 0x0058C180)
    virtual void GetMemoryFootprint(int *size, int *shared); // 0x005B18A0
    virtual ObjectNode *Instantiate(char **cursor, void *auxiliary, Object *owner, Object *target,
                                    ObjectBlueprint *objectBlueprint,
                                    Graphics::GraphicsDriver *readerWord); // 0x005B1A60
    virtual unsigned GetNodeSize();                   // 0x005B0C60
    virtual unsigned char GetUseVariationTint();      // 0x0058C170

    float length;              // +0x130
    float duration;            // +0x134
    ECBase::ECString name_138; // +0x138
    ECBase::ECString name2;    // +0x154
    bool flag170;              // +0x170
    char pad_0171[0xF];        // +0x171 to the end, nothing proves a field
};
} // namespace GraphicsStructures
typedef char
    ObjectNodeWeapontrailBlueprint_size[sizeof(GraphicsStructures::ObjectNodeWeapontrailBlueprint) == 0x180 ? 1 : -1];
typedef char ObjectNodeWeapontrailBlueprint_o138
    [offsetof(GraphicsStructures::ObjectNodeWeapontrailBlueprint, name_138) == 0x138 ? 1 : -1];
typedef char ObjectNodeWeapontrailBlueprint_o154
    [offsetof(GraphicsStructures::ObjectNodeWeapontrailBlueprint, name2) == 0x154 ? 1 : -1];
typedef char ObjectNodeWeapontrailBlueprint_o170
    [offsetof(GraphicsStructures::ObjectNodeWeapontrailBlueprint, flag170) == 0x170 ? 1 : -1];
