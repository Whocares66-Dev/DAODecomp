#include "gfx/GMemory.h"
#include <string.h>
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

struct GFxCharacterHandle
{
    int refs;
    void *owner;
    ~GFxCharacterHandle();
};
struct GFxMovieRoot
{
    struct ActionEntry;
    struct ActionQueueType
    {
        ActionEntry *InsertEntry(int);
    };
};
struct Node_9712E0
{
};
struct Result_9712E0;
struct Movie_9712E0;
struct Context_9712E0;
struct Event_9712E0;
struct GFxASCharacter : Node_9712E0
{
    void OnEventUnload();
    Result_9712E0 *FUN_0097DC20();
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
    virtual Movie_9712E0 *v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual Context_9712E0 *v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual bool v56(Event_9712E0 *);
};
struct PositionInfo;
template <class T> struct GArrayDataBase;
struct FUN_0097ED80_Object;

// From src/ThirdParty_Scaleform/0x00959520_FUN_00959520.cpp
void __fastcall FUN_00957FD0(void *);
struct State
{
    int x[4];
};
void __fastcall FUN_00980BF0(State *);
struct Node;
struct Array_959520
{
    void *data;
    void FUN_00924320(int);
};
struct CallbackVTable
{
    void *unk0;
    void(__fastcall *release)(void *, int);
};
struct Callback_959520
{
    int unk0, unk4;
    CallbackVTable *vtable;
};
struct Node
{
    Node *next;
    int unk4;
    GFxCharacterHandle *pair;
    Callback_959520 *callback;
    char pad10[0x10];
    State state;
    Array_959520 array;
};
struct Owner
{
    char pad0[0x58];
    Node *nodes;
};
// Cleans up the linked nodes and their associated resources.
// FUNCTION: 0x00959520
void __fastcall FUN_00959520(Owner *owner)
{
    FUN_00957FD0(owner);
    Node *node = owner->nodes;
    while (node)
    {
        Node *next = node->next;
        node->array.FUN_00924320(0);
        if (node->array.data)
            GMemory::Free(node->array.data);
        FUN_00980BF0(&node->state);
        Callback_959520 *callback = node->callback;
        if (callback)
            callback->vtable->release(callback, 0);
        GFxCharacterHandle *pair = node->pair;
        if (pair && --pair->refs <= 0)
        {
            pair->~GFxCharacterHandle();
            GMemory::Free(pair);
        }
        GMemory::Free(node);
        node = next;
    }
}

// From src/ThirdParty_Scaleform/0x0096A590_FUN_0096A590.cpp
struct ActionCallback
{
    void(__fastcall *unused)(void *, int);
    void(__fastcall *release)(void *, int);
};
struct ActionObject
{
    int pad[2];
    ActionCallback *ops;
};
struct Action_96A590
{
    int unk0, type;
    GFxCharacterHandle *object;
    ActionObject *callback;
    int unk10, unk14, unk18, unk1c;
};
struct Movie
{
    char pad[0xa18];
    GFxMovieRoot::ActionQueueType root;
};
struct FUN_0096A590_t
{
    char pad0[0x9c];
    Movie *movie;
    char padA0[0x128];
    unsigned char flags;
    void FUN_00966FD0(int, int, int, int);
    GFxCharacterHandle *FUN_0097DC20();
    void FUN_0096A590();
};
// Sets a flag and queues an action for this object.
// FUNCTION: 0x0096A590
void FUN_0096A590_t::FUN_0096A590()
{
    if (!(flags & 8))
    {
        flags |= 8;
        FUN_00966FD0(0, 0, 0, 4);
        struct Data
        {
            int first, second;
            short a;
            char b, c, d, e;
        };
        Data value;
        value.first = 1;
        value.second = 0;
        value.a = 0;
        value.b = 0;
        value.c = -1;
        value.d = 0;
        value.e = 0;
        Movie *m = movie;
        Action_96A590 *action = (Action_96A590 *)m->root.InsertEntry(6);
        action->type = 2;
        GFxCharacterHandle *obj = FUN_0097DC20();
        if (obj)
            ++obj->refs;
        GFxCharacterHandle *old = action->object;
        if (old && --old->refs <= 0)
        {
            old->~GFxCharacterHandle();
            GMemory::Free(old);
        }
        action->object = obj;
        _ReadWriteBarrier();
        if (action->callback)
            action->callback->ops->release(action->callback, 0);
        memset(&action->callback, 0, sizeof(action->callback));
        *(Data *)&action->unk10 = value;
    }
}

// From src/ThirdParty_Scaleform/0x0096B8B0_FUN_0096B8B0.cpp
// Candidate for 0x0096B8B0 FUN_0096B8B0.

struct Sub
{
    void FUN_0096B5A0(int v);
};
struct Data9c
{
    int pad[0xa8c / 4];
    Sub sub;
};
struct Values
{
    void FUN_009DB3F0();
};
class GFxSprite
{
  public:
    int FUN_00966C20();
    void FUN_0096B8B0();
    void *AddDisplayObject(PositionInfo *, int, GArrayDataBase<int> *, int, int, int, int, int, FUN_0097ED80_Object *);
    int pad0[0x9c / 4];
    Data9c *p9c;
    int pad1;
    Values values;
};
void __fastcall FUN_00964E90(GFxSprite *self);

// FUNCTION: 0x0096B8B0
void GFxSprite::FUN_0096B8B0()
{
    int iVar1 = FUN_00966C20();
    if (-1 < iVar1)
        p9c->sub.FUN_0096B5A0(iVar1);
    FUN_00964E90(this);
    values.FUN_009DB3F0();
    ((GFxASCharacter *)this)->OnEventUnload();
}

// From src/ThirdParty_Scaleform/0x0096BB70_FUN_0096BB70.cpp
struct Object;
struct Methods
{
    void(__fastcall *addref)(Object *);
    void(__fastcall *release)(Object *, int);
};
struct Array_96BB70
{
    void FUN_0096B1B0(Object **);
    void FUN_0096B5A0(unsigned);
};

struct Inner
{
    char pad[0xa8c];
    Array_96BB70 array;
};
struct Outer_96BB70
{
    char pad[0x1c0];
    Object *unk1C0;
    GFxCharacterHandle *FUN_0097DC20();
};
struct Object
{
    int unk0, unk4;
    Methods *unk8;
    char padC[0x90];
    Inner *unk9C;
    char padA0[0x11c];
    GFxCharacterHandle *unk1BC;
    Object *unk1C0;
    Outer_96BB70 *FUN_00966BF0();
    int FUN_00966C20();
    void FUN_0096BB70(Outer_96BB70 *);
};
__forceinline void AddRef(Object *p)
{
    if (p)
        p->unk8->addref(p);
}
// Widen the pointer test so VC8 preserves the original redundant null check.
struct Ptr
{
    Object *p;
    __forceinline Ptr(Object *v)
    {
        if (((unsigned __int64)(unsigned)v << 32) != 0)
            v->unk8->addref(v);
        p = v;
    }
};
// Updates the associated owner and maintains its reference in the owner's
// array.
// FUNCTION: 0x0096BB70
void Object::FUN_0096BB70(Outer_96BB70 *owner)
{
    Outer_96BB70 *old = FUN_00966BF0();
    if (old)
        old->unk1C0 = 0;
    int index = FUN_00966C20();
    if (owner)
    {
        GFxCharacterHandle *p = owner->FUN_0097DC20();
        if (p)
            ++p->refs;
        GFxCharacterHandle *q = unk1BC;
        if (q && --q->refs <= 0)
        {
            q->~GFxCharacterHandle();
            GMemory::Free(q);
        }
        unk1BC = p;
        if (index == -1)
        {
            Ptr self(this);
            unk9C->array.FUN_0096B1B0(&self.p);
            unk8->release(this, 0);
        }
        owner->unk1C0 = this;
    }
    else
    {
        GFxCharacterHandle *q = unk1BC;
        if (q && --q->refs <= 0)
        {
            q->~GFxCharacterHandle();
            GMemory::Free(q);
        }
        unk1BC = 0;
        if (index > -1)
            unk9C->array.FUN_0096B5A0(index);
    }
}

// From src/ThirdParty_Scaleform/0x009712E0_FUN_009712E0.cpp
struct GFxButtonCharacter;
struct ScaleformTable
{
};
struct ScaleformObject;
struct Value
{
    unsigned char type;
    int data[3];
    void FUN_00983360();
};
struct RefObj_9712E0
{
    char pad[12];
    int refs;
    char pad10[4];
    unsigned count;
    void FUN_009802B0();
    __forceinline void Release()
    {
        if (--refs == 0)
            FUN_009802B0();
    }
};
struct ScaleformObject : RefObj_9712E0
{
};

struct Result_9712E0
{
    int refs;
};

struct Event_9712E0
{
    unsigned type;
    unsigned unk4;
    unsigned short key;
    unsigned char unkA, unkB;
    unsigned unkC;
    ScaleformObject **FUN_00930FB0(ScaleformObject **, ScaleformTable *);
    __forceinline Event_9712E0 &operator=(const Event_9712E0 &e)
    {
        type = e.type;
        unk4 = e.unk4;
        *(unsigned *)&key = *(const unsigned *)&e.key;
        unkC = e.unkC;
        return *this;
    }
};
struct Resource;
struct Release
{
    void *v0;
    void(__fastcall *v1)(Resource *, int);
};
struct Resource
{
    int a, b;
    Release *release;
};
struct Action_9712E0
{
    int unk0, type;
    Result_9712E0 *result;
    Resource *unkC;
    Event_9712E0 event;
};
struct Holder
{
    bool Check(Node_9712E0 *);
};
struct Movie_9712E0
{
    bool Check(Node_9712E0 *);
    char pad[0xa14];
    GFxMovieRoot::ActionQueueType root;
    char pad2[0x9b];
    char unkAB4;
    bool FUN_00966FA0(int);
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
    virtual float v30(float, int);
};
struct Context_9712E0
{
    char pad[0x78];
    ScaleformTable table;
    char pad79[3];
    unsigned char version;
};
struct Interface
{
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
    virtual bool v13(ScaleformTable *, ScaleformObject **, Value *);
};
struct Handler
{
    void(__fastcall *down)(GFxButtonCharacter *);
    void(__fastcall *up)(GFxButtonCharacter *, int);
};
struct GFxButtonCharacter : GFxASCharacter
{
    char pad4[4];
    Handler *handler;
    char padC[0x60];
    Interface interface;
    bool FUN_009712E0(Event_9712E0 *, unsigned *);
};
// Dispatches button key events and queues the associated action.
// FUNCTION: 0x009712E0
bool GFxButtonCharacter::FUN_009712E0(Event_9712E0 *event, unsigned *flags)
{
    Context_9712E0 *context = v23();
    ScaleformTable *table = &context->table;
    ScaleformObject *object;
    event->FUN_00930FB0(&object, table);
    if (object->count > 0)
    {
        Value value;
        value.type = 0;
        if (event->type == 0x40 || event->type == 0x80)
        {
            if (interface.v13(table, &object, &value) && context->version >= 6 && v16()->FUN_00966FA0((int)this))
            {
                Movie_9712E0 *movie = v16();
                Action_9712E0 *action = (Action_9712E0 *)movie->root.InsertEntry(4);
                if (action)
                {
                    Event_9712E0 copy = *event;
                    action->type = 2;
                    Result_9712E0 *result = FUN_0097DC20();
                    if (result)
                        ++result->refs;
                    GFxCharacterHandle *old = (GFxCharacterHandle *)action->result;
                    if (old && --old->refs <= 0)
                    {
                        old->~GFxCharacterHandle();
                        GMemory::Free(old);
                    }
                    action->result = result;
                    _ReadWriteBarrier();
                    if (action->unkC)
                        action->unkC->release->v1(action->unkC, 0);
                    action->unkC = 0;
                    action->event = copy;
                }
            }
            if (value.type >= 5)
                value.FUN_00983360();
        }
    }
    if (event->type == 0x40)
    {
        if (!(*flags & 1))
        {
            Event_9712E0 e;
            e.type = 0x20000;
            e.unk4 = 0;
            e.key = event->key;
            e.unkA = event->unkA;
            e.unkB = 0;
            ((char *)&e)[12] = 0;
            ((char *)&e)[13] = 0;
            if (v56(&e))
                *flags |= 1;
        }
        Movie_9712E0 *movie = v16();
        if (movie->Check(reinterpret_cast<Node_9712E0 *>(this)) && movie->unkAB4 &&
            (event->key == 13 || event->key == 32))
        {
            Event_9712E0 e;
            e.type = 0x400;
            e.unk4 = 0;
            e.key = 0;
            e.unkA = 0;
            e.unkB = 0xff;
            ((char *)&e)[12] = 0;
            ((char *)&e)[13] = 0;
            v56(&e);
            handler->down(this);
            v16()->v30(0.0f, 0);
            e.type = 0x800;
            e.unk4 = 0;
            e.key = 0;
            e.unkA = 0;
            e.unkB = 0xff;
            ((char *)&e)[12] = 0;
            ((char *)&e)[13] = 0;
            v56(&e);
            handler->up(this, 0);
        }
    }
    object->Release();
    return true;
}

// From src/ThirdParty_Scaleform/0x0097A130_FUN_0097A130.cpp
struct ScaleformInitData
{
    int f0, f1;
    char pad[0x70];
    ScaleformInitData();
};
struct GRasterizer
{
    char pad[0x70];
    GRasterizer();
};
struct ScaleformSettings00947160
{
    char pad[0x50];
};
ScaleformSettings00947160 *__fastcall FUN_00947160(ScaleformSettings00947160 *);
struct Ref
{
    char pad[8];
    struct VTable
    {
        void(__thiscall *addref)(Ref *);
    } *vt;
};
struct Config
{
    char pad[0x14];
    int a, b, c, d;
};
struct Object_97A130
{
    Config *config;
    int a, b, c, d, e;
    Ref *r1, *r2, *r3;
    ScaleformInitData init;
    GRasterizer state;
    ScaleformSettings00947160 settings;
    int tail;
    char flag;
};
// Initializes settings and retains three optional references.
// FUNCTION: 0x0097A130
Object_97A130 *__fastcall FUN_0097A130(Object_97A130 *p, void *, Config *config, Ref *r1, Ref *r2, Ref *r3, int e,
                                       char flag)
{
    (Config *volatile &)p->config = config;
    p->a = 0x30;
    p->b = 3;
    p->c = 0x400;
    p->d = 0x400;
    p->e = e;
    Ref *x = (Ref *volatile &)r1;
    if (x)
        x->vt->addref(x);
    p->r1 = x;
    if (r2)
        r2->vt->addref(r2);
    p->r2 = r2;
    if (r3)
        r3->vt->addref(r3);
    p->r3 = r3;
    p->init.ScaleformInitData::ScaleformInitData();
    p->state.GRasterizer::GRasterizer();
    FUN_00947160(&p->settings);
    (volatile int &)p->tail = 0;
    p->flag = flag;
    Config *q = (Config *volatile &)p->config;
    if (q)
    {
        p->a = q->a;
        p->b = q->b;
        p->c = q->c;
        p->d = q->d;
    }
    p->init.f0 = p->c;
    p->init.f1 = p->d;
    return p;
}

// From src/ThirdParty_Scaleform/0x0097ED80_FUN_0097ED80.cpp
class GFxSprite;
struct GASObjectInterface
{
    GFxSprite *ToSprite();
};
struct Outer_97ED80
{
    char pad[0x6c];
    GASObjectInterface inner;
};
__forceinline GFxSprite *GetSprite(Outer_97ED80 *p)
{
    return p->inner.ToSprite();
}
template <class T> struct GArrayDataBase
{
    T *data;
    unsigned size, capacity;
    void Clear();
};
struct FUN_0097ED80_Object;
struct ReleaseVtbl
{
    void *a;
    void(__fastcall *release)(void *, int);
};
struct ReleaseObject
{
    int a, b;
    ReleaseVtbl *vtable;
};
struct ResourceId
{
    unsigned value;
    ResourceId(unsigned v) : value(v)
    {
    }
};
struct Cxform
{
    float a, b, c, d, e, f, g, h;
};
struct Matrix
{
    float a, b, c, d, e, f;
};
struct PositionInfo
{
    int data[19];
    ReleaseObject *ref;
    void FUN_009175B0(ResourceId, unsigned, bool, const Cxform &, bool, const Matrix &, float, unsigned short,
                      unsigned);
};
void *__fastcall FUN_0097B210(void *);
struct FUN_0097ED80_Object
{
    char pad0[0x14];
    int unk14;
    char pad18[8];
    float unk20;
    Outer_97ED80 *unk24;
    Cxform unk28;
    Matrix unk48;
    int unk60, unk64;
    unsigned short unk68;
    __forceinline float GetRatio() const
    {
        return unk20;
    }
    __forceinline const Cxform &GetCxform() const
    {
        return unk28;
    }
    __forceinline const Matrix &GetMatrix() const
    {
        return unk48;
    }
    __forceinline unsigned short GetClipDepth() const
    {
        return unk68;
    }
    void *FUN_0097ED80(int, unsigned, int);
};
// Adds a display object to the enclosing sprite and returns its associated
// object.
// FUNCTION: 0x0097ED80
void *FUN_0097ED80_Object::FUN_0097ED80(int a, unsigned b, int c)
{
    GFxSprite *sprite = GetSprite(unk24);
    if (sprite && b <= 0x7efffffd)
    {
        GArrayDataBase<int> array = {0, 0, 0};
        PositionInfo pos;
        pos.FUN_009175B0(unk14, b, 1, GetCxform(), 1, GetMatrix(), GetRatio(), GetClipDepth(), 0);
        void *result = FUN_0097B210(sprite->AddDisplayObject(&pos, a, &array, c, 1, -1, 0, 0, this));
        if (pos.ref)
            pos.ref->vtable->release(pos.ref, 0);
        array.Clear();
        return result;
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x0097FA40_FUN_0097FA40.cpp
struct CopyTarget;
struct Part88
{
    void FUN_0097F8D0(const Part88 &);
};
struct Block
{
    int v[8];
};
struct FUN_0097C210_Class
{
    virtual void v0();
    virtual void v1();
    char pad04[0x14];
    int unk18;
    char pad1c[0xc];
    Block unk28;
    float unk48, unk4c, unk50, unk54, unk58, unk5c;
    char pad60[0x18];
    GFxCharacterHandle *unk78;
    char pad7c[8];
    CopyTarget *unk84;
    Part88 unk88;
    void FUN_0097C210(const CopyTarget &);
    void FUN_0097FA40(FUN_0097C210_Class &);
};
// Copies state and transfers the referenced object from the source.
// FUNCTION: 0x0097FA40
void FUN_0097C210_Class::FUN_0097FA40(FUN_0097C210_Class &other)
{
    unk18 = other.unk18;
    unk28 = other.unk28;
    v1();
    unk48 = other.unk48;
    unk4c = other.unk4c;
    unk50 = other.unk50;
    unk54 = other.unk54;
    unk58 = other.unk58;
    unk5c = other.unk5c;
    unk88.FUN_0097F8D0(other.unk88);
    if (other.unk84)
        FUN_0097C210(*other.unk84);
    if (other.unk78)
        ++other.unk78->refs;
    GFxCharacterHandle *p = unk78;
    if (p && --p->refs <= 0)
    {
        p->~GFxCharacterHandle();
        GMemory::Free(p);
    }
    unk78 = other.unk78;
    p = other.unk78;
    if (p && --p->refs <= 0)
    {
        p->~GFxCharacterHandle();
        GMemory::Free(p);
    }
    other.unk78 = 0;
    if (unk78)
        unk78->owner = this;
}

// From src/ThirdParty_Scaleform/0x00980D20_FUN_00980D20.cpp
struct GASValueStorage
{
    unsigned int type;
    int a, b, c;
};
struct GASValue
{
    unsigned int type;
    int a, b, c;
    GASValue(int *param);
    void DropRefs();
};
struct FUN_00980D20
{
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
    virtual void v12(int **, void *, void *, unsigned char *);
    void Run(int **param1, int *param2);
};
// Initializes a value and passes it along with the input object to a virtual
// method.
// FUNCTION: 0x00980D20
void FUN_00980D20::Run(int **param1, int *param2)
{
    unsigned char type = 3;
    GASValueStorage value;
    void *field = (char *)*param1 + 0x124;
    v12(param1, field, &((GASValue *)&value)->GASValue::GASValue(param2), &type);
    if ((unsigned char)value.type >= 5)
        ((GASValue *)&value)->DropRefs();
}

// From src/ThirdParty_Scaleform/0x00981AE0_FUN_00981AE0.cpp
struct RefObj_981AE0
{
    int pad[3];
    int unkC;
    void FUN_009802B0();
};
struct Array54
{
    void *data;
    char pad[12];
    void FUN_00934CD0(int);
};
struct Array40
{
    void *data;
    char pad[16];
    void FUN_00934BF0(int);
};
struct Callback_981AE0
{
    char pad[8];
    void(__fastcall **functions)(Callback_981AE0 *, int);
};
class GASObject
{
  public:
    char pad[0x30];
    int *unk30;
    int unk34;
    GFxCharacterHandle *unk38;
    Callback_981AE0 *unk3C;
    Array40 unk40;
    Array54 unk54;
    RefObj_981AE0 *unk64;
    ~GASObject();
    void FUN_00981AE0();
};
// Releases the object's references and arrays, then destroys its GASObject
// base.
// FUNCTION: 0x00981AE0
void GASObject::FUN_00981AE0()
{
    Array54 *a = &unk54;
    RefObj_981AE0 *ref = unk64;
    if (--ref->unkC == 0)
        ref->FUN_009802B0();
    a->FUN_00934CD0(0);
    if (a->data)
        GMemory::Free(a->data);
    unk40.FUN_00934BF0(0);
    if (unk40.data)
        GMemory::Free(unk40.data);
    Callback_981AE0 *cb = unk3C;
    if (cb)
        cb->functions[1](cb, 0);
    GFxCharacterHandle *pair = unk38;
    if (pair && --pair->refs <= 0)
    {
        pair->~GFxCharacterHandle();
        GMemory::Free(pair);
    }
    int *p = unk30;
    if (p && --*p == 0)
        GMemory::Free(p);
    this->GASObject::~GASObject();
}
