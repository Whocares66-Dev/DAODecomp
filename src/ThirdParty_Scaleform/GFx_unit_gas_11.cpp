#include "GASObjectInterface.h"
#include <intrin.h>

// From src/ThirdParty_Scaleform/0x00967C90_GFxSprite_OnEvent.cpp
namespace GMemory
{
void __stdcall Free(void *);
}
class GFxSprite;
struct Result
{
    int refs;
    void FUN_0097B320();
};
class RefObj
{
  public:
    int a, b, c, refs, d, e;
    void FUN_009802B0();
    __forceinline void Release()
    {
        --refs;
        if (refs == 0)
            FUN_009802B0();
    }
};
struct ScaleformTable
{
};
struct ScaleformObject : RefObj
{
};
struct Event
{
    unsigned a, b, c, d;
    ScaleformObject **FUN_00930FB0(ScaleformObject **, ScaleformTable *);
};
struct Action
{
    int a, type;
    Result *result;
    GASObjectInterface::Data *data;
    Event event;
};
class GFxMovieRoot
{
  public:
    char pad[0xa18];
    GFxMovieRoot *actions();
    struct ActionQueueType
    {
        Action *InsertEntry(int);
    };
    bool FUN_0092B830(GFxSprite *);
    char more[0x9c];
    unsigned char flag;
};
struct RootContext
{
    char pad[0x78];
    ScaleformTable table;
};
struct Clip
{
    char pad[0x10];
    char object[4];
};
struct State
{
    char pad[0x30];
    unsigned char flags;
};
class GFxASCharacter
{
  public:
    Result *FUN_0097DC20();
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual GFxMovieRoot *vf40();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual RootContext *vf5C();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual bool OnEvent(Event *);
};
class GFxSprite : public GFxASCharacter
{
  public:
    virtual bool OnEvent(Event *);
    char pad04[0x6c];
    Clip *unk70;
    char pad74[0x24];
    State *unk98;
    char pad9c[0xa0];
    int env;
    GASValue value;
    char pad150[0x60];
    Clip *unk1B0;
    char pad1b4[0x14];
    unsigned char unk1C8;
    bool FUN_00967510(const char *, int);
    bool FUN_0097DF70(Event *);
};
// FUNCTION: 0x00967C90
bool GFxSprite::OnEvent(Event *ev)
{
    State *state = (unk1C8 & 0x40) ? unk98 : 0;
    Event *original = ev;
    if (state && (state->flags & 7))
    {
        unsigned char f = state->flags;
        switch (original->a)
        {
        case 0x1000:
        case 0x4000:
            if (f & 1)
                FUN_00967510("_up", 0);
            break;
        case 0x400:
            if (f & 2)
                FUN_00967510("_down", 0);
            break;
        case 0x800:
        case 0x2000:
        case 0x10000:
            if (f & 4)
                FUN_00967510("_over", 0);
            break;
        }
    }
    if (!FUN_0097DF70(original))
    {

        original->FUN_00930FB0((ScaleformObject **)&ev, &vf5C()->table);
        if (((ScaleformObject *)ev)->e)
        {
            GASValue v;
            bool found = false;
            v.type = found;
            Clip *clip = unk1B0;
            if (!clip)
                clip = unk70;
            if (clip &&
                ((GASObjectInterface *)clip->object)
                    ->GetMemberRaw(reinterpret_cast<GASStringContext *>(reinterpret_cast<GASEnvironment *>(&env)),
                                   *reinterpret_cast<const GASString *>(&ev), &v))
                found = true;
            GFxMovieRoot *root;
            if ((original->a != 0x40 && original->a != 0x80) ||
                (value.type >= 6 && (root = vf40())->FUN_0092B830(this) && root->flag))
            {
                if (found)
                {
                    if (v.type >= 5)
                        v.FUN_00983360();
                    ((ScaleformObject *)ev)->Release();
                    goto queue;
                }
            }
            if (v.type >= 5)
                v.FUN_00983360();
        }
        if (original->a == 4)
            unk1C8 |= 4;
        ((ScaleformObject *)ev)->Release();
        return false;
    }
queue:
    GFxMovieRoot *movie = vf40();
    Action *action = ((GFxMovieRoot::ActionQueueType *)((char *)movie + 0xa18))->InsertEntry(4);
    if (action)
    {
        Event copy = *original;
        action->type = 2;
        Result *result = FUN_0097DC20();
        if (result)
            ++result->refs;
        Result *old = action->result;
        if (old && --old->refs <= 0)
        {
            old->FUN_0097B320();
            GMemory::Free(old);
        }
        // Publish the new character handle before releasing the old action data.
        action->result = result;
        _ReadWriteBarrier();
        if (action->data)
            action->data->unk8->release(action->data, 0);
        action->data = 0;
        action->event.a = copy.a;
        action->event.b = copy.b;
        action->event.c = copy.c;
        action->event.d = copy.d;
    }
    return true;
}

// From src/ThirdParty_Scaleform/0x009BD3C0_FUN_009BD3C0.cpp
class Value
{
  public:
    unsigned char type;
    unsigned char pad1;
    short pad2;
    bool data;
    int other[2];
    void FUN_00983360() throw();
};
class RefThing
{
  public:
    int *FUN_00419080() throw();
};
namespace GMemory
{
void __stdcall Free(void *) throw();
}
class GASObject
{
  public:
    virtual ~GASObject() throw();
    void SetMemberRaw(int *, int *, Value *, bool *) throw();
    bool FUN_00920270(int *, const char *, Value *) throw();
    char pad[0x20];
    int *unk34;
    RefThing *unk38;
};
class GASFunctionObject
{
  public:
    virtual ~GASFunctionObject() throw();
    char pad[0xc];
};
class GASCFunctionObject : public GASFunctionObject, public GASObject
{
  public:
    GASCFunctionObject(int *);
    ~GASCFunctionObject() throw()
    {
    }
};
void FUN_009A4920(int *, GASObject *) throw();
extern int FUN_009BE430;
class GASStageCtorFunction : public GASCFunctionObject
{
  public:
    // Drops the shared reference before the function object goes.
    virtual ~GASStageCtorFunction() throw()
    {
        int *old = unk34;
        if (old && --*old == 0)
            GMemory::Free(old);
    }
    GASStageCtorFunction(int *, RefThing *);
};
// Initializes the stage constructor and its properties.
// FUNCTION: 0x009BD3C0
GASStageCtorFunction::GASStageCtorFunction(int *arg, RefThing *ref) : GASCFunctionObject(&FUN_009BE430)
{
    unk34 = 0;
    unk38 = ref;
    if (ref)
    {
        int *p = ref->FUN_00419080();
        int *old = unk34;
        if (old && --*old == 0)
            GMemory::Free(old);
        unk34 = p;
    }
    else
        unk34 = 0;
    FUN_009A4920(arg, this);
    Value v;
    bool &b = *(bool *)&ref;
    b = false;
    v.type = 10;
    GASObject::SetMemberRaw(arg, (int *)((char *)*arg + 0x1cc), &v, &b);
    if (v.type >= 5)
        v.FUN_00983360();
    b = false;
    v.type = 10;
    GASObject::SetMemberRaw(arg, (int *)((char *)*arg + 0x1d0), &v, &b);
    if (v.type >= 5)
        v.FUN_00983360();
    v.type = 10;
    FUN_00920270(arg, "scaleMode", &v);
    if (v.type >= 5)
        v.FUN_00983360();
    v.type = 10;
    FUN_00920270(arg, "align", &v);
    if (v.type >= 5)
        v.FUN_00983360();
    v.type = 2;
    v.data = 1;
    FUN_00920270(arg, "showMenu", &v);
    if (v.type >= 5)
        v.FUN_00983360();
}
