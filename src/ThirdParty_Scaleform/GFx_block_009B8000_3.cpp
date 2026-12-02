#include <new>
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)

namespace GMemory
{
void *__stdcall Alloc(unsigned);
}
struct Object;
struct State;
struct GFxHolder;
struct Dispatch
{
    void(__thiscall *addref)(Object *);
    void(__fastcall *release)(Object *, int);
};
struct Value
{
    union {
        unsigned char type;
        unsigned typeword;
    };
    int data;
    int rest[2];
    void FUN_00983360();
    double FUN_00983A20(GFxHolder *);
};
struct Object
{
    int unk0;
    unsigned unk4;
    union {
        Dispatch *unk8;
        unsigned marker;
    };
    int unkC;
    unsigned char iface[4];
    void FUN_009B67F0(int);
    void FUN_009B5E20(State *);
};
struct GASArrayObject : Object
{
    GASArrayObject(GFxHolder *) throw();
};
struct GFxHolder
{
    int pad[0x78 / 4];
    char *context;
};
struct ObjectValue : GASValue
{
    void FUN_00984200(Object *);
};
struct State
{
    int unk0;
    GASValue *result;
    GASObjectInterface *object;
    int pad[3];
    GFxHolder *holder;
    int count;
    char *FUN_00983430(unsigned);
};
template <class T> struct GPtr
{
    T *object;
    __forceinline GPtr(T *p) : object(p)
    {
        if (p)
            p->unk8->addref(p);
    }
    __forceinline GPtr(T *p, bool) : object(p)
    {
    }
};
__forceinline GPtr<Object> AllocateArray(State *state)
{
    void *p = GMemory::Alloc(0x48);
    Object *result;
    if (p)
    {
        ((Object *)p)->unk4 = 0x56471e89;
        ((Object *)p)->marker = 0x9fe1234a;
        result = new (p) GASArrayObject(state->holder);
    }
    else
        result = 0;
    return GPtr<Object>(result, false);
}
// Constructs an array from the argument state and returns it.

namespace GMemory
{
void __stdcall Free(void *);
}
struct GASArrayObject;
struct GASEnvironment;
struct GASNode;
struct GASNodeVTable
{
    void(__thiscall *acquire)(GASNode *);
    void(__fastcall *release)(GASNode *, int);
};
struct GASNodeObject;
struct GASNodeObjectVTable
{
    void *slots[20];
    bool(__thiscall *visit)(GASNodeObject *, void *, void *, int);
};
struct GASNodeObject
{
    GASNodeObjectVTable *vtable;
};
struct GASNode
{
    int unk0, unk4;
    GASNodeVTable *vtable;
    int unkC;
    GASNodeObject object;
};
struct GASKey
{
    int refs;
    char flag;
};
struct GASEntry
{
    GASKey *key;
    GASNode *value;
};
struct GASList
{
    GASEntry *entries;
    unsigned count;
};
template <class T, class E> class GASPrototype
{
  public:
    char pad0[0x60];
    GASList *list;
    bool FUN_009B8C20(void *, GASPrototype *);
};
// Searches the prototype's entries for a matching object.

class GASObject
{
  public:
    unsigned char FUN_00982F20(int value);
};

class GASBooleanObject
{
  public:
    char pad0[0x30];
    unsigned char value;
    void vfunction2(int value, GASObject *object);
};

// Sets the stored boolean from a GASObject conversion.

struct Node
{
    unsigned unk0;
    unsigned unk4;
};
struct Table
{
    Node *unk0;
    int FUN_009BB150(void *data, unsigned key);
    int FUN_009BB230(void *data);
};
unsigned __stdcall FUN_0090F100(const unsigned char *text, unsigned length, unsigned initial);
struct HashInput
{
    const unsigned char *text;
    unsigned length;
};
__forceinline HashInput GetInput(unsigned *entry)
{
    HashInput r;
    r.length = *entry & 0x7fffffff;
    r.text = (const unsigned char *)(entry + 3);
    return r;
}
// Looks up a record by hashing its string and returns its value.

// From src/ThirdParty_Scaleform/0x009B8C20_FUN_009B8C20.cpp
// FUNCTION: 0x009B8C20
template <> bool GASPrototype<GASArrayObject, GASEnvironment>::FUN_009B8C20(void *arg, GASPrototype *other)
{
    if (this == other)
        return true;
    if (list)
    {
        unsigned count = list->count;
        for (unsigned i = 0; i < count; ++i)
        {
            GASEntry *entry = &list->entries[i];
            if (entry->value && !entry->key->flag)
            {
                GASKey *key = entry->key;
                if (key && --key->refs == 0)
                    GMemory::Free(key);
                entry->key = 0;
                entry->value = 0;
            }
            GASNode *node = entry->value;
            if (node)
            {
                node->vtable->acquire(node);
                node->vtable->acquire(node);
                node->vtable->release(node, 0);
                if (node->object.vtable->visit(&node->object, arg, other, 1))
                {
                    node->vtable->release(node, 0);
                    return true;
                }
                node->vtable->release(node, 0);
            }
        }
    }
    return false;
}
