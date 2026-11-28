#include "GRefCountBaseImpl.h" // verified class header (tools/adopt.py)

template <class T> struct RefOps
{
    void(__fastcall *add)(T *);
    void(__fastcall *release)(T *, int);
};

// Character operations extend the verified reference-counted base.
class GFxASCharacter : public GRefCountBaseImpl
{
  public:
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual bool vfC8(GFxASCharacter *value, int flags);

    char pad10[0x14];
    int unk24;

    __forceinline RefOps<GFxASCharacter> *GetOps()
    {
        return reinterpret_cast<RefOps<GFxASCharacter> *>(pRefCountImpl);
    }
};

class Object
{
  public:
    virtual void vf0();
    int unk4;
    RefOps<Object> *ops;
    __forceinline RefOps<Object> *GetOps()
    {
        return ops;
    }

    GFxASCharacter *FUN_009AE890(void *, GFxASCharacter *, GFxASCharacter *, GFxASCharacter *);
};

struct Allocator
{
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual Object *vfC(int);
};

struct Result
{
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual int vf5C();
};

struct Ref
{
    int count;
    char flag;
};

void __cdecl FUN_009BF040(int, GFxASCharacter *, int);

class LookupData
{
  public:
    char pad0[0x10];
    Allocator allocator;
    char pad14[0xab0];
    Ref *unkAC4;
    GFxASCharacter *unkAC8;

    Result *FUN_0094E080(int key);
    void FUN_00951320(GFxASCharacter *value, GFxASCharacter *arg, int flags);
};

template <class T> static __forceinline void ReleaseIfPresent(T *ptr)
{
    if (ptr)
        ptr->GetOps()->release(ptr, 0);
}

// Lets the handler adjust the selection, then notifies listeners if the old
// object accepts the change.
// FUNCTION: 0x00951320
void LookupData::FUN_00951320(GFxASCharacter *value, GFxASCharacter *arg, int flags)
{
    if (unkAC8 && !unkAC4->flag)
    {
        Ref *ref = unkAC4;
        if (ref && --ref->count == 0)
            GMemory::Free(ref);
        unkAC4 = 0;
        unkAC8 = 0;
    }

    GFxASCharacter *old = unkAC8;
    if (old)
    {
        old->GetOps()->add(old);
        old->GetOps()->add(old);
        old->GetOps()->release(old, 0);
    }
    if (old == value)
    {
        ReleaseIfPresent(old);
        return;
    }

    Object *handler = allocator.vfC(0x1a);
    if (handler)
    {
        value = handler->FUN_009AE890(this, old, value, arg);
        if (old == value)
        {
            handler->GetOps()->release(handler, 0);
            ReleaseIfPresent(old);
            return;
        }
    }
    if (old && old->unk24 && !old->vfC8(value, flags))
    {
        ReleaseIfPresent(handler);
        old->GetOps()->release(old, 0);
        return;
    }

    if (value)
        value->vfC4();
    Result *result = FUN_0094E080(0);
    FUN_009BF040(result->vf5C(), value, flags);

    ReleaseIfPresent(handler);
    ReleaseIfPresent(old);
}
