#pragma once
// Drafted by tools/gen_headers.py for GraphicsStructures::ObjectNodeWeapontrail: verify and fix; every line is from what matched files prove.
// sizeof 0x1E0 (structs.csv / matched files), 0 virtual slots own, 4 overrides.
#include "Graphics/IRenderableNode.h"
#include "GraphicsStructures/ObjectNode.h"
#include "Quaternion.h"
#include <stddef.h>
class VisObj;

namespace GraphicsStructures {
class ObjectNodeWeapontrail : public GraphicsStructures::ObjectNode, public Graphics::IRenderableNode {
public:
    virtual ~ObjectNodeWeapontrail();  // override slot 0, 0x005B1880
    virtual void* GetName();  // override slot 10, 0x005B0F00
    virtual int GetKind();  // override slot 13, 0x005B0EF0
    virtual void CollectResourceFootprint(void*);  // override slot 28, 0x005B0D50
    // virtual ~ObjectNodeWeapontrail();  // override slot 0 of the table at +4, 0x005B0F10 (not declared: secondary table)
    // virtual ~ObjectNodeWeapontrail();  // override slot 0 of the table at +8, 0x005B0F30 (not declared: secondary table)
    // virtual ~ObjectNodeWeapontrail();  // override slot 0 of the table at +12, 0x005B0F50 (not declared: secondary table)
    // virtual void GetMemoryFootprint(int*,int*);  // override slot 1 of the table at +12, 0x005B0CD0 (not declared: secondary table)
    // virtual float* GetWorldMatrix();  // override slot 2 of the table at +384, 0x0055B430 (not declared: secondary table)
    // virtual float* GetModelWorldMatrix();  // override slot 3 of the table at +384, 0x005B0EE0 (not declared: secondary table)
    // virtual void Render(void* context);  // override slot 5 of the table at +384, 0x005B1840 (not declared: secondary table)
    // virtual void* GetMaterialInstance();  // override slot 6 of the table at +384, 0x0055B440 (not declared: secondary table)
    // virtual IBaseObject* GetOwnerObject();  // override slot 14 of the table at +384, 0x00541610 (not declared: secondary table)
    // virtual void UpdateBonePalette();  // override slot 16 of the table at +384, 0x005B1820 (not declared: secondary table)
    // virtual void RenderPasses(void*, void*, void*);  // override slot 17 of the table at +384, 0x005B0C70 (not declared: secondary table)
    // virtual bool RemoveTextureParameter(unsigned int name);  // override slot 23 of the table at +384, 0x005B0CB0 (not declared: secondary table)
    // virtual IRenderable* GetOwnerRenderable();  // override slot 33 of the table at +384, 0x0053D9A0 (not declared: secondary table)
    // virtual ~ObjectNodeWeapontrail();  // override slot 34 of the table at +384, 0x005B0F40 (not declared: secondary table)
    ObjectNodeWeapontrail(void* a, void* b);  // 0x005B1900
    void UpdateTrail();  // 0x005B0F60

    float length;  // +0x1AC
    void* segments;  // +0x1B0
    VisObj* field1b4;  // +0x1B4 structs.csv
    VisObj* field1b8;  // +0x1B8 structs.csv
    int segmentCount;  // +0x1BC
    bool enabled;  // +0x1C0
    bool resetPending;  // +0x1C1
    bool fading;  // +0x1C2
    bool curved;  // +0x1C3
    Quaternion previousRotation;  // +0x1C4 structs.csv
    float fadeProgress;  // +0x1D4
    char pad_01D8[0x8];  // +0x1D8 to the end, nothing proves a field
};
}
typedef char GraphicsStructures__ObjectNodeWeapontrail_off_length[offsetof(GraphicsStructures::ObjectNodeWeapontrail, length) == 0x1AC ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeWeapontrail_off_segments[offsetof(GraphicsStructures::ObjectNodeWeapontrail, segments) == 0x1B0 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeWeapontrail_off_field1b4[offsetof(GraphicsStructures::ObjectNodeWeapontrail, field1b4) == 0x1B4 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeWeapontrail_off_field1b8[offsetof(GraphicsStructures::ObjectNodeWeapontrail, field1b8) == 0x1B8 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeWeapontrail_off_segmentCount[offsetof(GraphicsStructures::ObjectNodeWeapontrail, segmentCount) == 0x1BC ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeWeapontrail_off_enabled[offsetof(GraphicsStructures::ObjectNodeWeapontrail, enabled) == 0x1C0 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeWeapontrail_off_resetPending[offsetof(GraphicsStructures::ObjectNodeWeapontrail, resetPending) == 0x1C1 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeWeapontrail_off_fading[offsetof(GraphicsStructures::ObjectNodeWeapontrail, fading) == 0x1C2 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeWeapontrail_off_curved[offsetof(GraphicsStructures::ObjectNodeWeapontrail, curved) == 0x1C3 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeWeapontrail_off_previousRotation[offsetof(GraphicsStructures::ObjectNodeWeapontrail, previousRotation) == 0x1C4 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeWeapontrail_off_fadeProgress[offsetof(GraphicsStructures::ObjectNodeWeapontrail, fadeProgress) == 0x1D4 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeWeapontrail_size[sizeof(GraphicsStructures::ObjectNodeWeapontrail) == 0x1E0 ? 1 : -1];
