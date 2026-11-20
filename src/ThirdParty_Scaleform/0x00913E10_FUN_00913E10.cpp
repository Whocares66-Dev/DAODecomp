// Scalar deleting destructor of a GFxResource-derived class: releases two members.
struct Owner;
struct OwnerVt {
    void* f0;
    void (__fastcall *f1)(Owner* self, int zero);
};
struct Owner {
    int unk0;
    int unk4;
    OwnerVt* vt;
};
struct Releaser {
    virtual void v0();
    virtual void v1();
    virtual void Release(int id);
};
namespace GMemory { void __stdcall Free(void* ptr); }

inline void* operator new(unsigned int, void* p) { return p; }
struct GFxResource {
    GFxResource() {}
    virtual GFxResource* Destroy(unsigned char flags);
};
struct Derived : public GFxResource {
    int unk4;
    int unk8;
    Owner* owner;
    Releaser* rel;
    int relId;
    virtual GFxResource* Destroy(unsigned char flags);
};

// FUNCTION: 0x00913E10
GFxResource* Derived::Destroy(unsigned char flags)
{
    if (rel)
        rel->Release(relId);
    if (owner)
        owner->vt->f1(owner, 0);
    new (this) GFxResource;
    if (flags & 1)
        GMemory::Free(this);
    return this;
}
