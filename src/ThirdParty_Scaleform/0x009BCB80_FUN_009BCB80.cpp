#include <intrin.h>
#include <string.h>

struct GASStringNode {
    int unk0[3];
    int refs;

    void FUN_009802B0();

    __forceinline void Release() {
        --refs;
        if (refs == 0)
            FUN_009802B0();
    }
};

struct GASString {
    GASStringNode* node;
};

struct GASValue {
    unsigned char type;
    GASStringNode* node;
    int unk8[2];

    void FUN_00983360();
};

struct State {
    GASValue* cur;
    GASValue* base;
    GASValue* end;
    GASValue* previous;
    void* blocks;
    unsigned count;
};

struct GASStringManager {
    GASStringNode* FUN_00980310(const char* key, int length, unsigned flags);
};

struct GASGlobalContext {
    char pad0[0x23c];
    GASStringManager strings;
};

struct GASEnvironment {
    char pad0[8];
    State state;
    char pad20[0x58];
    GASGlobalContext* global;
};

struct GRefCountBaseImpl {
    virtual ~GRefCountBaseImpl();
    int unk4[3];
};

struct GASObjectInterface {
    virtual ~GASObjectInterface();
};

struct GASObject : GRefCountBaseImpl, GASObjectInterface {};
struct GASLoadVarsObject : GASObject {
    void FUN_009BCB80(GASEnvironment* env, const GASString& data);
};

void __fastcall FUN_00925520(State*);
void __fastcall FUN_00926290(State*);
void __cdecl FUN_009A44B0(GASEnvironment*, GASObjectInterface*, const GASString&, int, int);

// Pushes the received string, invokes onData with one argument, and pops the string.
// FUNCTION: 0x009BCB80
void GASLoadVarsObject::FUN_009BCB80(GASEnvironment* env, const GASString& data) {
    State* s = &env->state;
    ++s->cur;
    if (s->cur >= s->end)
        FUN_00925520(s);
    if (GASValue* value = s->cur) {
        value->type = 5;
        GASStringNode* node = data.node;
        value->node = node;
        ++node->refs;
    }

    GASObjectInterface* target = this;
    int index = (s->cur - s->base) + s->count * 32 - 32;
    GASGlobalContext* owner = env->global;
    GASString name;
    name.node = owner->strings.FUN_00980310("onData", strlen("onData"), 0);
    ++name.node->refs;
    FUN_009A44B0(env, target, name, 1, index);
    name.node->Release();

    if (s->cur->type >= 5)
        s->cur->FUN_00983360();
    --s->cur;
    if (s->cur < s->base)
        FUN_00926290(s);
}
