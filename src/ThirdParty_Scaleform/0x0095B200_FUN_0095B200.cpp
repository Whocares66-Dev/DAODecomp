// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include <new.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include "gfx/GFxCharacter.h"
class GFxMovieRoot;
struct Event
{
    int type;
    char flag;
    int unk8;
    unsigned index;
};
class Listener
{
  public:
    virtual void a();
    virtual void notify(GFxMovieRoot *, Event *);
};
class State
{
  public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void set(GFxMovieRoot *);
    virtual bool test(GFxMovieRoot *);
    __forceinline void release()
    {
        void(__fastcall * *v)(void *, int) = *(void(__fastcall ***)(void *, int))((char *)this + 8);
        v[1](this, 0);
    }
};
class Shared
{
  public:
    virtual void a();
    virtual void b();
    virtual void c();
    virtual State *get(int);
};
class ResourceDef
{
  public:
    char pad[0x10];
    void *unk10;
    __forceinline void *Get() const throw()
    {
        return unk10;
    }
};
class Resource : public GFxResource
{
  public:
    char pad[0x10];
    ResourceDef *unk1C;
};
class MovieDef
{
  public:
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual Resource *resource();
};
class UnknownOwner
{
  public:
    void FUN_00939190();
};
class Data
{
  public:
    void FUN_00951840(unsigned);
};
class FUN_00955BD0_t
{
  public:
    void FUN_00955BD0();
};
class ScaleformObject
{
  public:
    void FUN_009B3C00();
};
class GFxSprite : public GRefCountBaseImpl
{
  public:
    GFxSprite(void *, Resource *, GFxMovieRoot *, void *, GFxResourceId, int) throw();
    void FUN_00964F80(int);
    char pad[0x1c0];
    static void *operator new(unsigned n)
    {
        void *p = GMemory::Alloc(n);
        if (p)
        {
            ((int *)p)[1] = 0x56471e89;
            ((unsigned *)p)[2] = 0x9fe1234a;
        }
        return p;
    }
    __forceinline void release()
    {
        void(__fastcall * *v)(void *, int) = *(void(__fastcall ***)(void *, int))((char *)this + 8);
        v[1](this, 0);
    }
};
class GFxMovieRoot
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual float Advance(float, int);
    char pad4[0xc];
    Shared shared;
    char pad14[0x10];
    MovieDef *def;
    char pad28[0xa4];
    Listener *listener;
    char padD0[0x8e8];
    unsigned count;
    char pad9BC[0xe];
    char dirty;
    char pad9CB[5];
    ScaleformObject *object;
    UnknownOwner *owner;
    char pad9D8[0x14];
    FUN_00955BD0_t *unk9EC;
    char pad9F0[0xc5];
    char flag;
    char padAB6[2];
    Data data;
    char padABC[0x10];
    GPtr<GFxCharacterHandle> pair;
    short unkAD0;
    char padAD2[0x12];
    char e4, e5, e6, e7;
    char padAE8[4];
    void *unkAEC;
    void FUN_0095B200();
    bool FUN_00957E90(int);
    bool FUN_00955340(int, GFxSprite *);
    void FUN_00958480(GFxSprite *);
};
// Resets the movie root and creates a new root sprite.
// FUNCTION: 0x0095B200
void GFxMovieRoot::FUN_0095B200()
{
    if (!def)
        return;
    bool notified = false;
    State *state = shared.get(26);
    if (state && state->test(this))
    {
        notified = true;
        state->set(0);
    }
    void *oldMemory = unkAEC;
    GMemory::Free(oldMemory);
    unkAEC = 0;
    Resource *resource = def->resource();
    if (resource)
        resource->AddRef();
    FUN_00957E90(0);
    owner->FUN_00939190();
    pair.Clear();
    if (flag)
    {
        data.FUN_00951840(0);
        flag = 0;
    }
    unkAD0 = 0;
    e7 = 0;
    e6 = 0;
    e5 = 0;
    _ReadWriteBarrier();
    e4 = 0;
    GFxSprite *sprite = new GFxSprite(resource->unk1C->Get(), resource, this, 0, GFxResourceId(), 0);
    if (!sprite)
    {
        if (resource)
            resource->Release();
        if (state)
            state->release();
        return;
    }
    {
        if (listener)
            for (unsigned i = 0; i < count; ++i)
            {
                Event a;
                a.flag = 0;
                a.type = 10;
                a.unk8 = 0;
                a.index = i;
                listener->notify(this, &a);
                Event b;
                b.flag = 0;
                b.type = 12;
                b.unk8 = 0;
                b.index = i;
                listener->notify(this, &b);
            }
        object->FUN_009B3C00();
        FUN_00955BD0_t *p = unk9EC;
        if (p)
        {
            p->FUN_00955BD0();
            GMemory::Free(p);
        }
        unk9EC = 0;
        sprite->FUN_00964F80(0);
        FUN_00955340(0, sprite);
        FUN_00958480(sprite);
        if (notified)
            state->set(this);
        Advance(0.0f, 0);
        dirty = 1;
        sprite->release();
    }
    if (resource)
        resource->Release();
    if (state)
        state->release();
}
