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

// From src/ThirdParty_Scaleform/0x009B8740_FUN_009B8740.cpp
// FUNCTION: 0x009B8740
void FUN_009B8740(State *state)
{
    Object *obj;
    if (state->object && ((int(__thiscall *)(GASObjectInterface *))(*(void ***)state->object)[2])(state->object) == 7 &&
        !((bool(__thiscall *)(GASObjectInterface *))(*(void ***)state->object)[18])(state->object))
    {
        obj = state->object ? (Object *)((char *)state->object - 0x10) : 0;
        if (obj)
            obj->unk8->addref(obj);
    }
    else
    {
        obj = AllocateArray(state).object;
    }
    {
        bool flag = true;
        Value value;
        value.type = 4;
        value.data = 0;
        ((void(__thiscall *)(void *, GFxHolder *, void *, Value *, bool *))(*(void ***)obj->iface)[4])(
            obj->iface, state->holder, state->holder->context + 0x238, &value, &flag);
        if (value.type >= 5)
            value.FUN_00983360();
    }
    if (state->count)
    {
        if (state->count == 1)
        {
            char type = *state->FUN_00983430(0);
            if (type == 3 || type == 4)
            {
                obj->FUN_009B67F0((int)((Value *)state->FUN_00983430(0))->FUN_00983A20(state->holder));
            }
            else
                obj->FUN_009B5E20(state);
        }
        else
            obj->FUN_009B5E20(state);
    }
    static_cast<ObjectValue *>(state->result)->FUN_00984200(obj);
    obj->unk8->release(obj, 0);
}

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

// From src/ThirdParty_Scaleform/0x009BB230_FUN_009BB230.cpp
// FUNCTION: 0x009BB230
int Table::FUN_009BB230(void *data)
{
    if (unk0 != 0)
    {
        unsigned *entry = *(unsigned **)data;
        HashInput input = GetInput(entry);
        unsigned hash = FUN_0090F100(input.text, input.length, 0x1505);
        unsigned mask = unk0->unk4;
        int index = FUN_009BB150(data, mask & hash);
        if (index >= 0)
        {
            int result = index * 16 + 12 + (int)unk0;
            if (result != 0)
                return result + 4;
        }
    }
    return 0;
}
