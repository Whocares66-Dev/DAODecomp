
struct RefObj
{
    int unk0[3];
    int refs;
    unsigned hash;
    void FUN_009802B0();
};
struct Value
{
    unsigned char type;
    char pad[15];
    void FUN_00983360();
};
struct Node
{
    RefObj *ref;
    Value value;
    Node *next;
    bool keep;
};
struct Entry
{
    int unk0;
    Node *node;
    int unk8;
};
struct Table
{
    int count;
    unsigned mask;
    int unk8;
    Entry entries[1];
};
struct Hash
{
    Table *table;
    void FUN_00953720(RefObj **);
};
struct Key
{
    RefObj *ref;
};
struct Arg;
struct Sink
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Add(void *, Node *, Value *, bool *);
};
struct Arg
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
    virtual void *Process();
    char pad[0x68];
    Sink sink;
    Key *FUN_0097DC20();
};
struct Owner
{
    char pad[0xa14];
    Hash hash;
};
namespace GMemory
{
void __stdcall Free(void *);
}
int __fastcall FUN_0097C0A0(Table **, void *, RefObj **, unsigned);
void __fastcall FUN_00956380(Table **, void *, RefObj ***);
// Processes a hash chain, retaining marked nodes and releasing the others.

struct Link
{
    char pad0[0x28];
    void *unk28;
};
struct Object
{
    char pad0[0x28];
    Link *unk28;
    char unk2C[4];
    char unk30[0x2e0];
    void *unk310;
};
// Unnamed receiver: FUN_009575E0 saves incoming ecx and writes its fields.
struct Unnamed
{
    void FUN_009575E0(void *, int, void *);
    void FUN_009585D0(Object *, int);
};
// Forwards the selected stream, argument, and nested value to the same
// receiver.

class GFxMovieRoot
{
  public:
    char pad0[0x9b8];
    unsigned int field_0x9B8;
    void vfunction49(unsigned int v);
};

struct Item
{
    virtual void Destroy(int);
};
struct Array
{
    Item **items;
    unsigned count;
};
// Destroys each item and clears the array.

struct Wrapper;
struct Object;
struct Vec
{
    float a, b, c, d;
    void FUN_0095BA50(Wrapper *obj);
};
void __fastcall FUN_009D6050(Object *self, int, int a, int b, int c, float x, float y);

// Stand-in owner (class unknown): ints at +0..+8, two floats at +0xc/+0x10, a
// Vec array at +0x14, count at +0x18.
struct Owner_0095BB00
{
    int a, b, c;
    float x, y;
    Vec *vecs;
    unsigned count;
    void FUN_0095BB00(Wrapper *obj);
};

// Forwards a, b, c (minus one each) and the two floats to FUN_009D6050, then
// passes obj to each Vec in the array.

// From src/ThirdParty_Scaleform/0x00958480_FUN_00958480.cpp
// FUNCTION: 0x00958480
void __fastcall FUN_00958480(Owner *self, void *, Arg *arg)
{
    Key *key = arg->FUN_0097DC20();
    RefObj **obj = &key->ref;
    obj += 3;
    Hash *hash = &self->hash;
    Table *table = hash->table;

    if (!table)
        return;
    int index =
        ((int(__thiscall *)(Table **, RefObj **, unsigned))FUN_0097C0A0)(&hash->table, obj, (*obj)->hash & table->mask);
    if (index < 0)
        return;
    Entry *entry = &table->entries[index];
    if (!entry)
        return;
    Node *initial = entry->node;
    Node *head = 0;
    Node *tail = 0;
    for (Node *node = initial; node;)
    {
        bool flag = false;
        arg->sink.Add(arg->Process(), node, &node->value, &flag);
        Node *next = node->next;
        if (node->keep)
        {
            if (!head)
                head = tail = node;
            else
            {
                tail->next = node;
                tail = node;
            }
            node->next = 0;
        }
        else
        {
            if (node->value.type >= 5)
                node->value.FUN_00983360();
            RefObj *ref = node->ref;
            if (--ref->refs == 0)
                ref->FUN_009802B0();
            GMemory::Free(node);
        }
        node = next;
    }
    if (head)
    {
        if (head == initial)
            return;
        RefObj **k = obj;
        Node **p = &head;
        struct Pair
        {
            RefObj **key;
            Node **value;
        } pair = {k, p};
        ((void(__thiscall *)(Table **, RefObj ***))FUN_00956380)(&hash->table, (RefObj ***)&pair);
    }
    else
        hash->FUN_00953720(obj);
}

// From src/ThirdParty_Scaleform/0x009585D0_FUN_009585D0.cpp
// FUNCTION: 0x009585D0
void Unnamed::FUN_009585D0(Object *object, int arg)
{
    void *value = object->unk310;
    if (!value)
        value = object->unk30;
    FUN_009575E0(value, arg, object->unk28->unk28);
}

// From src/ThirdParty_Scaleform/0x0095BA00_FUN_0095BA00.cpp
// FUNCTION: 0x0095BA00
void __fastcall FUN_0095BA00(Array *array)
{
    unsigned i = 0;
    if (i < array->count)
    {
        do
        {
            array->items[i]->Destroy(0);
            ++i;
        } while (i < array->count);
    }
    array->items = 0;
    array->count = 0;
}

// From src/ThirdParty_Scaleform/0x0095BB00_FUN_0095BB00.cpp
// FUNCTION: 0x0095BB00
void Owner_0095BB00::FUN_0095BB00(Wrapper *obj)
{
    int a1 = a - 1;
    FUN_009D6050((Object *)obj, a1, a1, b - 1, c - 1, x, y);
    unsigned n = count;
    if (n > 0)
    {
        int off = 0;
        do
        {
            ((Vec *)((char *)vecs + off))->FUN_0095BA50(obj);
            off += 16;
            n--;
        } while (n != 0);
    }
}
