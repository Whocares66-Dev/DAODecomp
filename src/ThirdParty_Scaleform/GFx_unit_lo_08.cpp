// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR

#include "gfx/GRefCount.h"
#include <windows.h>
#include <new>
#include "GFxTextImageDesc.h" // verified class header (tools/adopt.py)

struct TypeObject;
struct TypeVtable
{
    void *a;
    void *b;
    int(__thiscall *getType)(TypeObject *);
};
struct TypeObject
{
    TypeVtable *vtable;
};
struct GASEnvironment;
struct RefObj
{
    char pad[12];
    int refs;
    void FUN_009802B0();
};
struct StringData
{
    char *text;
    int unk4;
    volatile LONG refs;
};
struct Object
{
    StringData *data;
    Object *FUN_0090F2A0(const char *);
    void FUN_00926AA0(const char *);
};
struct Container
{
    void FUN_009936E0(GFxTextImageDesc *);
};
struct GFxObj
{
    char pad[0x14e];
    unsigned char flags;
    Container *FUN_009284E0();
};
struct FUN_00926EC0_Object
{
    GFxTextImageDesc **FUN_00926EC0(Object *);
};
struct Interface
{
    char pad[0x9c];
    GFxObj *text;
    char padA0[0x50];
    FUN_00926EC0_Object *substitutions;
    void FUN_00926AA0(const char *);
};
void __fastcall FUN_0091FE10(Interface *);
struct RefCountedObject;
void __fastcall FUN_00948990(RefCountedObject *);
struct ImageObject
{
    char pad[0x10];
    TypeObject type;
    char pad14[0x1c];
    GFxImageResource *resource;
};
struct Value
{
    unsigned char type;
    char pad[3];
    unsigned char data;
    void FUN_00983360();
    ImageObject *FUN_00983120(GASEnvironment *);
    RefObj **FUN_00983980(RefObj **, GASEnvironment *, int);
};
struct Args
{
    int unk0;
    Value *result;
    TypeObject *object;
    int pad[3];
    GASEnvironment *env;
    int count;
    Value *FUN_00983430(unsigned);
};
class GASTextFieldProto
{
  public:
    static void updateImageSubstitution(Args *);
};
// From src/ThirdParty_Scaleform/0x00928520_GASTextFieldProto_updateImageSubstitution.cpp
// FUNCTION: 0x00928520
void GASTextFieldProto::updateImageSubstitution(Args *args)
{
    Value *result = args->result;
    result->FUN_00983360();
    result->type = 2;
    result->data = 0;
    if (args->object && args->object->vtable->getType(args->object) == 4)
    {
        Interface *field = args->object ? (Interface *)((char *)args->object - 0x6c) : 0;
        if (args->count >= 1)
        {
            RefObj *str;
            args->FUN_00983430(0)->FUN_00983980(&str, args->env, -1);
            if (field->substitutions)
            {
                Object key;
                key.FUN_0090F2A0(*(char **)str);
                GFxTextImageDesc **found = field->substitutions->FUN_00926EC0(&key);
                StringData *data = key.data;
                if (InterlockedExchangeAdd(&data->refs, -1) - 1 == 0)
                    GMemory::Free(data);
                if (found)
                {
                    GFxTextImageDesc *desc = *found;
                    if (args->count >= 2)
                    {
                        if (args->FUN_00983430(1)->type == 1 || args->FUN_00983430(1)->type == 0)
                        {
                            Container *c = field->text->FUN_009284E0();
                            if (c)
                            {
                                c->FUN_009936E0(desc);
                                field->text->flags |= 2;
                                field->FUN_00926AA0(*(char **)str);
                                FUN_0091FE10(field);
                            }
                        }
                        else
                        {
                            ImageObject *image = args->FUN_00983430(1)->FUN_00983120(args->env);
                            if (image && image->type.vtable->getType(&image->type) == 0x1a)
                            {
                                GFxImageResource *resource = image->resource;
                                GFxShapeWithStyles *shape = (GFxShapeWithStyles *)GMemory::Alloc(0x88);
                                if (shape)
                                    shape = ::new (shape) GFxShapeWithStyles(0x1fe2);
                                else
                                    shape = 0;
                                shape->SetToImage(resource, true);
                                if (shape)
                                    shape->AddRef();
                                GFxShapeWithStyles *&descShape =
                                    reinterpret_cast<GFxShapeWithStyles *&>(desc->pImageShape);
                                if (descShape)
                                    FUN_00948990((RefCountedObject *)descShape);
                                descShape = shape;
                                FUN_0091FE10(field);
                                if (shape)
                                    FUN_00948990((RefCountedObject *)shape);
                            }
                        }
                    }
                }
            }
            RefObj *temp = str;
            --temp->refs;
            if (temp->refs == 0)
                temp->FUN_009802B0();
        }
    }
}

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
// From src/ThirdParty_Scaleform/0x0095B200_FUN_0095B200.cpp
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

#include "gfx/GFxMorphCharacter.h"
#include "gfx/GFxConstShapeNoStyles.h"

// Initializes morph shape state and allocates its two endpoint shapes.
// From src/ThirdParty_Scaleform/0x0095DB60_FUN_0095DB60.cpp
// FUNCTION: 0x0095DB60
GFxMorphCharacterDef::GFxMorphCharacterDef() : LastRatio(-1.0f), pMesh(0)
{
    pShape1 = new GFxConstShapeNoStyles();
    pShape2 = new GFxConstShapeNoStyles();
}

#include "gfx/GFxButtonCharacter.h"
#include "gfx/GFxAction.h"

// Returns GFxMouseCursorEvent::HAND if the button is enabled and its
// useHandCursor member is truthy, else ARROW.
// From src/ThirdParty_Scaleform/0x00970420_FUN_00970420.cpp
// FUNCTION: 0x00970420
UInt __fastcall FUN_00970420(const GFxButtonCharacter *pthis)
{
    const GASEnvironment *penv = pthis->GetASEnvironment();
    GASValue val;
    if (penv && pthis->GetEnabled())
    {
        if (const_cast<GFxButtonCharacter *>(pthis)->GetMemberRaw(penv->GetSC(),
                                                                  penv->GetBuiltin(GASBuiltin_useHandCursor), &val))
        {
            if (val.ToBool(penv))
                return GFxMouseCursorEvent::HAND;
        }
    }
    return GFxMouseCursorEvent::ARROW;
}
