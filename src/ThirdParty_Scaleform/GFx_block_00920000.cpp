#include <string.h>
#include <intrin.h>

struct State;
void __fastcall FUN_00980BF0(State *);
struct GASValue
{
    unsigned char type;
    unsigned char pad1;
    unsigned short pad2;
    int pad4, pad8, padC;
    GASValue *FUN_00983020(GASValue *, unsigned int);
    void FUN_00980E50(GASValue *);
    void FUN_00983360();
};
struct GASObject
{
    void vfunction13(void *, void *, GASValue *, void *);
};
union Arg {
    GASValue *value;
    unsigned char type;
};
// Copies a value and invokes the object operation with a temporary value.

struct Rec
{
    int unk0;
    int value;
    int unk8;
    int unkC;
};
// Finds the lower bound of the key in an array of records.

struct RCNode;
struct RCFunctions
{
    void(__fastcall *addRef)(RCNode *);
    void(__fastcall *release)(RCNode *, int);
};
struct RCNode
{
    int unk0;
    int unk4;
    RCFunctions *unk8;
};
struct RCPtr
{
    void *p;
    RCNode *unk4;
    void Assign(const RCPtr &other);
    RCPtr &FUN_009201F0(const RCPtr &other);
};
// Assigns both the reference-counted pointer and its associated node.

struct RefCounted
{
    int pad0[3];
    int references;
    void FUN_009802B0();
};
struct RefHolder
{
    RefCounted *value;
    void Assign(RefCounted **other);
};

// Calls virtual slot 0x30 with a temporary string node built from a C string.
struct StrNode
{
    int unk0, unk4, unk8;
    int refCount;
    void FUN_009802B0();
};
struct StrPool
{
    StrNode *FUN_00980310(const char *s, int len, int flag);
};
struct StrHolder
{
    StrNode *node;
};
struct Sub
{
    char pad2[0x22c];
    StrPool pool;
};
struct Owner
{
    char pad[0x10];
    Sub sub;
};
struct Ctx
{
    Owner *owner;
};
struct Obj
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
    virtual bool Slot30(Ctx *ctx, StrHolder *s, int a, int b);
    bool FUN_009202F0(Ctx *ctx, const char *name, int a, int b);
};

static __forceinline int StrLen(const char *s)
{
    const char *e = s + 1;
    char c;
    do
    {
        c = *s;
        s++;
    } while (c);
    return (int)(s - e);
}

struct Node
{
    int pad[3];
    int refs;
    void FUN_009802B0();
};
__forceinline void Release(Node *node)
{
    --node->refs;
    _ReadWriteBarrier();
    int *refs = &node->refs;
    if (*refs == 0)
        node->FUN_009802B0();
}
struct Manager
{
    Node *FUN_00980310(const char *, unsigned, int);
};
struct ContextInner
{
    char pad[0x22c];
    Manager manager;
};
struct Context
{
    char pad[0x10];
    ContextInner inner;
};
struct Argument
{
    Context *context;
};
struct ScaleformObject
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
    virtual bool invoke(Argument *, Node **, int);
    bool FUN_00920370(Argument *, const char *, int);
};
// Interns a string, forwards it to a virtual method, and releases it.

class GFxEditTextCharacter
{
  public:
    class TextDocumentListener
    {
      public:
        unsigned short vfunction8(int first, unsigned short second);
    };
};

// From src/ThirdParty_Scaleform/0x009200A0_FUN_009200A0.cpp
// FUNCTION: 0x009200A0
bool __fastcall FUN_009200A0(char *self, void *, int **context, Arg arg)
{
    GASValue temp;
    ((GASValue *)(self + 0x3c))->FUN_00980E50(arg.value->FUN_00983020(&temp, 0));
    FUN_00980BF0((State *)&temp);
    arg.type = 3;
    temp.type = 10;
    ((GASObject *)(self + 0x10))->vfunction13(context, (char *)*context + 0x124, &temp, &arg);
    if (temp.type >= 5)
        temp.FUN_00983360();
    return true;
}

// From src/ThirdParty_Scaleform/0x00920110_FUN_00920110.cpp
// FUNCTION: 0x00920110
float FUN_00920110(float param_1)
{
    float result = (float)(param_1 * 20.0);
    return result;
}

// From src/ThirdParty_Scaleform/0x00920130_FUN_00920130.cpp
// FUNCTION: 0x00920130
double FUN_00920130(double value)
{
    return value / 20.0;
}

// From src/ThirdParty_Scaleform/0x00920150_FUN_00920150.cpp
// FUNCTION: 0x00920150
int FUN_00920150(int *param_1, int param_2)
{
    int i = 0;
    int n = param_1[1];
    if (0 < n)
    {
        do
        {
            int half = n >> 1;
            if (((Rec *)param_1[0])[half + i].value - *(int *)((char *)param_2 + 4) < 0)
            {
                i = half + i + 1;
                n += -1 - half;
            }
            else
                n = half;
        } while (0 < n);
    }
    return i;
}

// From src/ThirdParty_Scaleform/0x009201A0_FUN_009201A0.cpp
// FUNCTION: 0x009201A0
int FUN_009201A0(int **sequence, int *key)
{
    int count = ((int *)sequence)[1];
    int index = 0;
    if (count > 0)
    {
        int *entries = *sequence;
        int value = *key;
        do
        {
            int half = count >> 1;
            int middle = index + half;
            if (entries[middle * 4 + 1] - value < 0)
            {
                index = middle + 1;
                count += -1 - half;
            }
            else
            {
                count = half;
            }
        } while (count > 0);
    }
    return index;
}

// From src/ThirdParty_Scaleform/0x009201F0_FUN_009201F0.cpp
// FUNCTION: 0x009201F0
RCPtr &RCPtr::FUN_009201F0(const RCPtr &other)
{
    Assign(other);
    RCNode *node = other.unk4;
    if (node)
        node->unk8->addRef(node);
    if (unk4)
        unk4->unk8->release(unk4, 0);
    unk4 = other.unk4;
    return *this;
}

// From src/ThirdParty_Scaleform/0x00920240_FUN_00920240.cpp
// FUNCTION: 0x00920240
void RefHolder::Assign(RefCounted **other)
{
    RefCounted *incoming = *other;
    incoming->references++;
    RefCounted *old = value;
    old->references--;
    if (old->references == 0)
        old->FUN_009802B0();
    value = incoming;
}

// From src/ThirdParty_Scaleform/0x009202F0_FUN_009202F0.cpp
// FUNCTION: 0x009202F0
bool Obj::FUN_009202F0(Ctx *ctx, const char *name, int a, int b)
{
    StrHolder h;
    Sub *sub = &ctx->owner->sub;
    const char *nm = name;
    h.node = sub->pool.FUN_00980310(nm, (int)strlen(nm), 0);
    h.node->refCount++;
    bool r = Slot30(ctx, &h, a, b);
    StrNode *n = h.node;
    n->refCount--;
    if (n->refCount == 0)
        n->FUN_009802B0();
    return r;
}

// From src/ThirdParty_Scaleform/0x00920370_FUN_00920370.cpp
// FUNCTION: 0x00920370
bool ScaleformObject::FUN_00920370(Argument *arg, const char *text, int value)
{
    ContextInner *inner = &arg->context->inner;
    unsigned length = strlen(text);
    Node *node = inner->manager.FUN_00980310(text, length, 0);
    ++node->refs;
    bool result = invoke(arg, &node, value);
    Release(node);
    return result;
}

// From src/ThirdParty_Scaleform/0x00920650_FUN_00920650.cpp
// FUNCTION: 0x00920650
unsigned short GFxEditTextCharacter::TextDocumentListener::vfunction8(int first, unsigned short second)
{
    return second;
}

// From src/ThirdParty_Scaleform/0x00920A40_FUN_00920A40.cpp
// FUNCTION: 0x00920A40
int __fastcall FUN_00920A40(void *self)
{
    int *p = *(int **)((char *)self + 0xCC);
    if (p != 0 && *p != 0)
        return 1;
    return 0;
}
