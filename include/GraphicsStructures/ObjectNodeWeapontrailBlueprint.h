#pragma once
// GraphicsStructures::ObjectNodeWeapontrailBlueprint: an ObjectNodeBlueprint (0x130) plus two ints, two wide strings
// and a flag. Size 0x180: ReadWeapontrailBlueprint's operator new takes 0x180 (push 0x180 at 0x0058FB07) before the
// constructor 0x0058C080.
#include "GraphicsStructures/ObjectNodeBlueprint.h"
#include <string>
#include <stddef.h>

namespace GraphicsStructures {
class ObjectNodeWeapontrailBlueprint : public ObjectNodeBlueprint {
public:
    ObjectNodeWeapontrailBlueprint();  // 0x0058C080
    virtual ~ObjectNodeWeapontrailBlueprint();  // 0x0058C180 (scalar deleting), body 0x0058C0F0
    virtual void GetMemoryFootprint(int* size, int* shared);  // 0x005B18A0
    virtual unsigned GetNodeSize();  // 0x005B0C60
    virtual unsigned char GetUseVariationTint();  // 0x0058C170

    int unk130;  // +0x130
    int unk134;  // +0x134
    std::wstring name_138;  // +0x138
    std::wstring name2;  // +0x154
    bool flag170;  // +0x170
    char pad_0171[0xF];  // +0x171 to the end, nothing proves a field
};
}
typedef char ObjectNodeWeapontrailBlueprint_size[sizeof(GraphicsStructures::ObjectNodeWeapontrailBlueprint) == 0x180 ? 1 : -1];
typedef char ObjectNodeWeapontrailBlueprint_o138[offsetof(GraphicsStructures::ObjectNodeWeapontrailBlueprint, name_138) == 0x138 ? 1 : -1];
typedef char ObjectNodeWeapontrailBlueprint_o154[offsetof(GraphicsStructures::ObjectNodeWeapontrailBlueprint, name2) == 0x154 ? 1 : -1];
typedef char ObjectNodeWeapontrailBlueprint_o170[offsetof(GraphicsStructures::ObjectNodeWeapontrailBlueprint, flag170) == 0x170 ? 1 : -1];
