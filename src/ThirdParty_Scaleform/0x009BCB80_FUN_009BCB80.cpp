#include <string.h>
#include "GRefCountBaseImpl.h"
// The context header carries a separate declaration of its reference-count base.
#define GRefCountBaseImpl GlobalContextRefCountBaseImpl
#include "GASGlobalContext.h"
#undef GRefCountBaseImpl
#include "GASEnvironment.h"
// The interface header carries a minimal environment declaration of its own.
#define GASEnvironment ObjectInterfaceEnvironment
#include "GASObjectInterface.h"
#undef GASEnvironment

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

struct ValueStack {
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

struct GASObject : GRefCountBaseImpl, GASObjectInterface {};
struct GASLoadVarsObject : GASObject {
    void FUN_009BCB80(GASEnvironment* env, const GASString& data);
};

void __fastcall FUN_00925520(ValueStack*);
void __fastcall FUN_00926290(ValueStack*);
void __cdecl FUN_009A44B0(GASEnvironment*, GASObjectInterface*, const GASString&, int, int);

// Pushes the received string, invokes onData with one argument, and pops the string.
// FUNCTION: 0x009BCB80
void GASLoadVarsObject::FUN_009BCB80(GASEnvironment* env, const GASString& data) {
    ValueStack* s = reinterpret_cast<ValueStack*>(&env->stack);
    ++s->cur;
    if (s->cur >= s->end)
        FUN_00925520(s);
    if (GASValue* value = s->cur) {
        value->type = 5;
        GASStringNode* node = data.node;
        value->data0 = reinterpret_cast<int>(node);
        ++node->refs;
    }

    GASObjectInterface* target = this;
    int index = (s->cur - s->base) + s->count * 32 - 32;
    GASGlobalContext* owner = reinterpret_cast<GASGlobalContext*>(env->unk78);
    GASString name;
    name.node = reinterpret_cast<GASStringManager*>(&owner->pad14[0x23c - 0x14])->FUN_00980310("onData", strlen("onData"), 0);
    ++name.node->refs;
    FUN_009A44B0(env, target, name, 1, index);
    name.node->Release();

    if (s->cur->type >= 5)
        s->cur->FUN_00983360();
    --s->cur;
    if (s->cur < s->base)
        FUN_00926290(s);
}
