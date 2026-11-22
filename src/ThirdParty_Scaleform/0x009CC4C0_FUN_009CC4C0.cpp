class GMemory {
public:
    static void* __stdcall Alloc(unsigned size) throw();
    static void __stdcall Free(void* ptr) throw();
};

struct GASEnvironment;
struct ScaleformObject;
struct RefThing;

struct RefObj {
    int pad0[3];
    int refs;
    void FUN_009802B0() throw();

    __forceinline void Release() throw() {
        --refs;
        if (refs == 0)
            FUN_009802B0();
    }
};

struct Counted {
    RefObj* p;
    Counted() throw() {}
    __forceinline ~Counted() throw() { p->Release(); }
};

// The temporary used by the function-value conversion owns two references.
struct State {
    void* unk0;
    void* unk4;
    unsigned char unk8;
    State() throw() {}
    ~State() throw();
};

#pragma pack(push, 4)
struct GASValue {
    unsigned char type;
    unsigned char unk1, unk2, unk3;
    double number;
    int unkC;

    void FUN_00983360() throw();
    State* FUN_00983020(State*, GASEnvironment*) throw();
    Counted* FUN_00983980(Counted*, GASEnvironment*, int) const throw();
    RefThing* FUN_00983120(GASEnvironment*) throw();
    struct GFxASCharacter* FUN_00982CA0(GASEnvironment*) throw();
    double FUN_00983A20(GASEnvironment*) throw();
    void FUN_00983480(const GASValue*) throw();
};
#pragma pack(pop)

struct Result {
    int refs;
    void FUN_0097B320();
};

struct GFxASCharacter;
struct GFxCharacter {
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
    virtual void f18();
    virtual void f19();
    virtual void f20();
    virtual GFxASCharacter* get();
};

struct GFxASCharacter : GFxCharacter {
    Result* FUN_0097DC20();
};

struct Source {
    RefObj** unk0;
};

struct GASEnvironment {
    int pad0[0x74 / 4];
    GFxCharacter* provider;
    Source source;

    __forceinline Source* GetSource() { return &source; }
    __forceinline GFxCharacter* GetProvider() { return provider; }
};

struct GFxArrayData {
    GASValue* data;
    unsigned size;
    unsigned capacity;
    void FUN_00924320(unsigned);
};

struct Item {
    int pad0[8];
    GFxArrayData array;
    int interval;
    float unk30;
    unsigned sequence;
    Result* result;
    int unk3C;

    Item* FUN_009CBE80(const State*, Source*) throw();
    Item* FUN_009CBEE0(RefThing*, const Counted*) throw();
    Item* FUN_009CBF60(GFxASCharacter*, const Counted*) throw();
    void FUN_00956050();
    void FUN_009CBD50(ScaleformObject*);
};

struct ScaleformObject {
    unsigned Add(Item*);
};

struct GASFnCall {
    int unk0;
    GASValue* result;
    int pad8[4];
    GASEnvironment* env;
    int count;

    GASValue* FUN_00983430(unsigned index) throw();
    __forceinline bool HasArguments(int index) const { return count > index; }
};

ScaleformObject* __fastcall FUN_00930D10(GASEnvironment*);

// Registers a timer for a function or named method and returns its numeric ID.
// FUNCTION: 0x009CC4C0
void FUN_009CC4C0(GASFnCall* call) {
    GASValue* out = call->result;
    out->FUN_00983360();
    out->type = 0;
    if (call->count < 2)
        return;

    int intervalIndex = 1;
    Item* item;
    unsigned char type = call->FUN_00983430(0)->type;
    if (type == 8)
        goto makeFunction;
    if (type == 11) {
    makeFunction:
        Item* p = static_cast<Item*>(GMemory::Alloc(sizeof(Item)));
        item = p ? p->FUN_009CBE80(
                       call->FUN_00983430(0)->FUN_00983020(&State(), call->env),
                       call->env->GetSource()) : 0;
    } else if (call->FUN_00983430(0)->type == 6) {
        Item* p = static_cast<Item*>(GMemory::Alloc(sizeof(Item)));
        item = p ? p->FUN_009CBEE0(
                       call->FUN_00983430(0)->FUN_00983120(call->env),
                       call->FUN_00983430(1)->FUN_00983980(&Counted(), call->env, -1)) : 0;
        intervalIndex = 2;
    } else if (call->FUN_00983430(0)->type == 7) {
        Item* p = static_cast<Item*>(GMemory::Alloc(sizeof(Item)));
        item = p ? p->FUN_009CBF60(
                       call->FUN_00983430(0)->FUN_00982CA0(call->env),
                       call->FUN_00983430(1)->FUN_00983980(&Counted(), call->env, -1)) : 0;
        intervalIndex = 2;
    } else {
        return;
    }

    int i = intervalIndex;
    if (!call->HasArguments(i)) {
        if (item) {
            item->FUN_00956050();
            GMemory::Free(item);
        }
        return;
    }

    GFxCharacter* provider = call->env->GetProvider();
    if (provider) {
        Result* handle = provider->get()->FUN_0097DC20();
        if (handle)
            ++handle->refs;
        Result* old = item->result;
        if (old && --old->refs <= 0) {
            old->FUN_0097B320();
            GMemory::Free(old);
        }
        item->result = handle;
    }

    GASValue* number = call->FUN_00983430(i);
    item->interval = (int)number->FUN_00983A20(call->env);
    ++i;
    if (i < call->count) {
        GFxArrayData* array = &item->array;
        do {
            GASValue* value = call->FUN_00983430(i);
            unsigned n = array->size + 1;
            array->FUN_00924320(n);
            (array->data + n - 1)->FUN_00983480(value);
            ++i;
        } while (i < call->count);
    }

    ScaleformObject* owner = FUN_00930D10(call->env);
    int id = owner->Add(item);
    out = call->result;
    if (out->type >= 5)
        out->FUN_00983360();
    out->type = 3;
    out->number = (double)id;
    item->FUN_009CBD50(owner);
}
