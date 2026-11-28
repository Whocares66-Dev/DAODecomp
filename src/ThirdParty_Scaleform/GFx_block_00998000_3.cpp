
struct Object;
struct Methods
{
    void(__fastcall *first)(Object *);
    void(__fastcall *second)(Object *, int);
};
struct Object
{
    int unk0, unk4;
    Methods *unk8;
};

template <class T> struct GPtr
{
    T *p;
    __forceinline GPtr(const GPtr &other)
    {
        T *q = (Object *volatile &)other.p;
        if (q)
            q->unk8->first(q);
        p = other.p;
    }
    __forceinline void release() throw()
    {
        if (p)
            p->unk8->second(p, 0);
    }
    __forceinline void clear()
    {
        if (p)
            p->unk8->second(p, 0);
        p = 0;
    }
};
struct State
{
    int pad0[7];
    GPtr<Object> unk1C;
};
void __fastcall FUN_00998DA0(Object *);
// Releases the object held at offset 0x1c.

class GASEnvironment;
class GASObject
{
  public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual bool vfC(void *, GASObject *);
    int pad4[4];
    GASObject *next;
    virtual bool InstanceOf(GASEnvironment *, const GASObject *, bool) const;
};
// Walks the linked object chain, testing identity or a virtual predicate.

struct Ref
{
    int pad[3];
    int unkC;
};
struct Ptr
{
    Ref *p;
    __forceinline Ptr(const Ptr &other) : p(other.p)
    {
        ++p->unkC;
    }
};
struct Payload
{
    unsigned char unk0, unk1;
    void FUN_00982A50(const Payload &);
    __forceinline Payload(const Payload &other)
    {
        FUN_00982A50(other);
        unk1 = other.unk1;
    }
};
struct Obj
{
    int unk0;
    Ptr ref;
    Payload payload;
    Obj(const Obj &other);
};
// Copies fields and the payload while retaining the referenced object.

struct SharedData
{
    int unk0, unk4, unk8, refs;
    void FUN_009802B0();
};
struct Buffer
{
    unsigned char unk0, unk1;
    void FUN_00983480(const Buffer *data);
    __forceinline Buffer &operator=(const Buffer &other)
    {
        FUN_00983480(&other);
        unk1 = other.unk1;
        return *this;
    }
};
struct Value
{
    SharedData *data;
    Buffer buffer;
    Value &operator=(const Value &other);
};
// Copies a reference-counted value and its embedded buffer.

struct Node
{
    const char *text;
    void *manager;
    Node *lowercase;
    int refs;
    unsigned hash;
    void FUN_009808A0();
};

struct StringRef
{
    Node *node;
    __forceinline bool equals(const StringRef &other) const
    {
        if (!other.node->lowercase)
            other.node->FUN_009808A0();
        return node->lowercase == other.node->lowercase;
    }
};

struct Entry
{
    int next;
    StringRef key;
    int unk8, unkC, unk10, unk14, unk18, unk1C, unk20;
    __forceinline bool matches(const StringRef *s) const
    {
        return s->equals(key);
    }
};
struct Table
{
    int unk0;
    unsigned mask;
    Entry entries[1];
};
struct HashTable
{
    Table *table;
    int FUN_0099BAE0(const StringRef *const &key, unsigned index);
};
// Returns the hash-chain index of the entry with the same lowercase string
// node.

// From src/ThirdParty_Scaleform/0x0099B640_FUN_0099B640.cpp
// FUNCTION: 0x0099B640
bool GASObject::InstanceOf(GASEnvironment *penv, const GASObject *prototype, bool inclInterfaces) const
{
    void *a = penv;
    GASObject *b = (GASObject *)prototype;
    bool test = inclInterfaces;
    GASObject *p = (GASObject *)((char *)this - 0x10);
    while (p)
    {
        if (test)
        {
            if (p->vfC(a, b))
                return true;
        }
        else if (p == b)
            return true;
        p = p->next;
    }
    return false;
}

// From src/ThirdParty_Scaleform/0x0099B6D0_FUN_0099B6D0.cpp
// FUNCTION: 0x0099B6D0
Obj::Obj(const Obj &other) : unk0(other.unk0), ref(other.ref), payload(other.payload)
{
}

// From src/ThirdParty_Scaleform/0x0099B750_FUN_0099B750.cpp
// FUNCTION: 0x0099B750
Value &Value::operator=(const Value &other)
{
    SharedData *data = other.data;
    ++data->refs;
    SharedData *old = this->data;
    if (--old->refs == 0)
        old->FUN_009802B0();
    this->data = data;
    buffer = other.buffer;
    return *this;
}

// From src/ThirdParty_Scaleform/0x0099BAE0_FUN_0099BAE0.cpp
// FUNCTION: 0x0099BAE0
int HashTable::FUN_0099BAE0(const StringRef *const &key, unsigned index)
{
    Table *t = table;
    Entry *e = &t->entries[index];
    unsigned current = index;
    if (e->next == -2 || (e->key.node->hash & t->mask) != index)
        return -1;
    do
    {
        if ((t->mask & e->key.node->hash) == index)
        {
            if (e->matches(key))
                return current;
        }
        current = e->next;
        if (current == -1)
            return -1;
        t = table;
        e = &t->entries[current];
    } while (true);
}
