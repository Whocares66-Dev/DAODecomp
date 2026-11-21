struct GMemory {
    static void* __stdcall Alloc(unsigned size);
    static void __stdcall Free(void* block);
};

struct GASStringNode {
    unsigned unk0[3];
    unsigned refCount;
    unsigned hash;
};

struct GASString {
    GASStringNode* node;
};

struct GASObject;
struct Interface {
    void (__fastcall *add)(GASObject*);
    void (__fastcall *release)(GASObject*, int);
};

struct GASObject {
    int unk0, unk4;
    Interface* ops;
};

struct FUN_0097B320_t {
    int refs;
    void ReleasePair();
};

struct State {
    GASObject* unk0;
    GASObject* unk4;
    unsigned char flags;
    void FUN_00980BA0(GASObject*, unsigned char);
    void FUN_00980E50(const State&);
};
void __fastcall FUN_00980BF0(State*);

struct Value {
    GASObject* object;
    FUN_0097B320_t* ref;
    State state;
};

struct Args {
    const GASString& key;
    const Value& value;

    __forceinline Args(const GASString& key, const Value& value) : key(key), value(value) {}
};

struct Table {
    void* buckets;
    __forceinline void* operator new(unsigned size) { return GMemory::Alloc(size); }
    __forceinline Table() : buckets(0) {}
    void FUN_00958600(const Args&, unsigned hash);
};

struct FUN_0095B880_t {
    char pad0[0x9ec];
    Table* table;
    void FUN_0095B880(const GASString&, FUN_0097B320_t*, GASObject*, const State&);
};

// Retains the object and character reference and inserts the copied state under the string key.
// FUNCTION: 0x0095B880
void FUN_0095B880_t::FUN_0095B880(const GASString& key, FUN_0097B320_t* ref,
                                   GASObject* object, const State& other)
{
    if (!table)
        table = new Table;
    Value value;
    value.object = 0;
    value.ref = 0;
    value.state.FUN_00980BA0(0, 0);
    if (object)
        object->ops->add(object);
    if (value.object)
        value.object->ops->release(value.object, 0);
    value.object = object;

    if (ref)
        ++ref->refs;
    if (value.ref) {
        FUN_0097B320_t* old = value.ref;
        --old->refs;
        if (old->refs <= 0) {
            old->ReleasePair();
            GMemory::Free(old);
        }
    }
    value.ref = ref;
    value.state.FUN_00980E50(other);

    unsigned hash = key.node->hash;
    table->FUN_00958600(Args(key, value), hash);

    FUN_00980BF0(&value.state);
    if (value.ref) {
        FUN_0097B320_t* old = value.ref;
        --old->refs;
        if (old->refs <= 0) {
            old->ReleasePair();
            GMemory::Free(old);
        }
    }
    if (value.object)
        value.object->ops->release(value.object, 0);
}

