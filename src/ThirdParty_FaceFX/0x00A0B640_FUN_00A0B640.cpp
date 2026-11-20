#include <intrin.h>
struct FxNamedObject { int unk0, unk4; void vfunction4(void*); };
struct FxName { int unk0; void FUN_00A0F520(const char*, int, int); };
struct FxAnimGroup { virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C(void*); };
void* FUN_00A09630(void*, void*);
namespace OC3Ent { namespace Face {
struct FxAnimSet : FxNamedObject { FxName name; FxAnimGroup group; void vfunction4(void*); };
}}
// Registers the animation set and processes its name and group.
// FUNCTION: 0x00A0B640
void OC3Ent::Face::FxAnimSet::vfunction4(void* p) {
    FxNamedObject::vfunction4(p);
    ((FxName*)p)->FUN_00A0F520("FxAnimSet", 0, 0);
    FxAnimGroup* g = &group;
    void* value = FUN_00A09630(p, &name);
    g->vf0C(value);
    _ReadWriteBarrier();
}

