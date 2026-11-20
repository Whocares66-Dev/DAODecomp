#include <intrin.h>
struct GRefCountBaseImpl {
    GRefCountBaseImpl();
    bool SetRefCountMode(unsigned int) throw();
    virtual ~GRefCountBaseImpl() throw() {}
    int unk4, unk8, unkC;
};
struct RefOps { void (__fastcall *add)(void*); void (__fastcall *release)(void*, int); };
struct Ref { int unk0, unk4; RefOps* ops; };
struct GFxImageFileInfoKeyData : GRefCountBaseImpl {
    Ref *unk10, *unk14, *unk18;
    GFxImageFileInfoKeyData(Ref*, Ref*, Ref*) throw();
    virtual ~GFxImageFileInfoKeyData() throw();
};
// Initializes the three reference-counted pointers.
// FUNCTION: 0x0097AD70
GFxImageFileInfoKeyData::GFxImageFileInfoKeyData(Ref* a, Ref* b, Ref* c) throw() {
    unk10 = 0; unk14 = 0; _ReadWriteBarrier(); unk18 = 0;
    SetRefCountMode(1);
    if (a) a->ops->add(a);
    if (unk18) unk18->ops->release(unk18, 0);
    unk18 = a;
    if (b) b->ops->add(b);
    if (unk10) unk10->ops->release(unk10, 0);
    unk10 = b;
    if (c) c->ops->add(c);
    if (unk14) unk14->ops->release(unk14, 0);
    unk14 = c;
}







