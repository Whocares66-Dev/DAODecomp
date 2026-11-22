struct RefCount {
    int unk0, unk4, unk8;
    int count;
    void FUN_009802B0();
    __forceinline int GetCount() const { return count; }
};

struct GASFnCall;
struct GFxASCharacter;
struct GASEnvironment;

struct State {
    void* function;
    void* frame;
    unsigned flags;
    void FUN_00980BF0() throw();
    void FUN_00980CD0(const GASFnCall&, int);
};

struct GASValue {
    unsigned char type;
    int unk4, unk8, unkC;
    GASValue* FUN_00982C00(GFxASCharacter*);
    State* FUN_00983020(State*, unsigned);
    void FUN_00983360();
    __forceinline void Release() {
        if (type >= 5)
            FUN_00983360();
    }
};

template<class T> struct GFxLogBase {
    virtual ~GFxLogBase() throw() {}
    virtual bool vf04();
};

struct GASFnCall : GFxLogBase<GASFnCall> {
    GASValue* result;
    void* receiver;
    State state;
    GASEnvironment* environment;
    int count, index;
    GASFnCall(GASValue*, const GASValue&, GASEnvironment*, int, int);
    __forceinline ~GASFnCall() throw() { state.FUN_00980BF0(); }
    virtual bool vf04();
};

struct Context {
    GASValue* top;
    GASValue* begin;
    GASValue* end;
    GASValue* previous;
    void* blocks;
    unsigned pageCount;
    void FUN_00926290();
    __forceinline int GetTopIndex() const { return (top - begin) + pageCount * 32 - 32; }
};

struct GASEnvironment {
    int unk0, unk4;
    Context stack;
    char pad20[0x58];
    struct Table { int pad0[4]; RefCount* entries[0x50]; } *table;
    void FUN_00926F20(const GASValue&);
    void FUN_00936EF0(const int&);
};

struct Lookup {
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0C();
    virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1C();
    virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2C();
    virtual void f30();
    virtual bool f34(GASEnvironment::Table*&, RefCount* const&, GASValue&);
};

struct GFxASCharacter {
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0C();
    virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1C();
    virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2C();
    virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3C();
    virtual void f40(); virtual void f44(); virtual void f48(); virtual void f4C();
    virtual void f50(); virtual void f54(); virtual void f58();
    virtual GASEnvironment* f5C();
    char pad04[0x68];
    Lookup lookup;
    void FUN_0097E910(int, GFxASCharacter*, int);
};

// Dispatches a focus event with the other character or a null value on the action stack.
// FUNCTION: 0x0097E910
void GFxASCharacter::FUN_0097E910(int event, GFxASCharacter* other, int)
{
    struct Locals {
        RefCount* name;
        State handler;
        GASValue member;
        GASValue result;
        GASValue receiver;
        struct { int result, receiver, frame, state0, state1, state2, env, count, index; } callStorage;
    } locals;
    locals.member.type = 0;
    GASEnvironment* env = f5C();
    if (env) {
        int id = event == 1 ? 0x4e : 0x4f;
        locals.name = env->table->entries[id];
        ++locals.name->count;
        if (lookup.f34(env->table, locals.name, locals.member)) {
            locals.member.FUN_00983020(&locals.handler, 0);
            if (locals.handler.function) {
                if (other) {
                    env->FUN_00926F20(*locals.receiver.FUN_00982C00(other));
                    locals.receiver.Release();
                } else {
                    const int nullType = 1;
                    env->FUN_00936EF0(nullType);
                }
                Context* stack = &env->stack;
                int index = stack->GetTopIndex();
                locals.result.type = 0;
                GASFnCall* call = reinterpret_cast<GASFnCall*>(&locals.callStorage);
                locals.handler.FUN_00980CD0(call->GASFnCall::GASFnCall(
                    &locals.result, *locals.receiver.FUN_00982C00(this), env, 1, index), 0);
                call->GASFnCall::~GASFnCall();
                locals.receiver.Release();
                stack->top->Release();
                --stack->top;
                if (stack->top < stack->begin)
                    stack->FUN_00926290();
                locals.result.Release();
            }
            locals.handler.FUN_00980BF0();
        }
        RefCount* ref = locals.name;
        --ref->count;
        if (ref->GetCount() == 0)
            ref->FUN_009802B0();
        locals.member.Release();
        return;
    }
    locals.member.Release();
}
