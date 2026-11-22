#include <string.h>
#include "GASGlobalContext.h"  // verified class header (tools/adopt.py)

class GMemory {
public:
    static void* __stdcall Alloc(unsigned size);
};

struct GASStringNode {
    int pad0[3];
    unsigned refCount;

    void FUN_009802B0();

    __forceinline void Release() {
        --refCount;
        if (refCount == 0)
            FUN_009802B0();
    }
};

struct GASStringManager {
    GASStringNode* FUN_00980310(const char* name, int length, unsigned flags);
};

struct StringInternView {
    char pad0[0x22c];
    GASStringManager strings;

    __forceinline GASStringNode* Intern(const char* name) {
        return strings.FUN_00980310(name, strlen(name), 0);
    }
};

struct GASStringContext {
    GASGlobalContext* global;
};

struct GASFnCall;
typedef void (*NativeFunction)(const GASFnCall&);

struct GASCFunctionObject {
    int unk0;
    unsigned unk4, unk8;
    int padC[10];

    GASCFunctionObject(GASStringContext*, int, NativeFunction) throw();

    static __forceinline void* operator new(unsigned size) throw() {
        GASCFunctionObject* object = static_cast<GASCFunctionObject*>(GMemory::Alloc(size));
        if (object) {
            object->unk4 = 0x56471e89;
            object->unk8 = 0x9fe1234a;
        }
        return object;
    }
};

struct State {
    GASCFunctionObject* function;
    void* unk4;
    unsigned char unk8;

    void FUN_00980BD0(GASCFunctionObject*, unsigned char);
};

void __fastcall FUN_00980BF0(State*);

struct GASValue {
    unsigned char type;
    int unk4[3];

    void FUN_00982C80(State*);
    void FUN_00983360();
};

struct GASObject {
    void vfunction13(GASStringContext*, GASStringNode**, GASValue*, unsigned char*);
};

struct Pair {
    const char* name;
    NativeFunction function;
};

// Registers the native functions in a null-terminated table as prototype members.
// FUNCTION: 0x009AC430
void __fastcall FUN_009AC430(char* self, void*, GASStringContext* context, const Pair* entries, int arg) {
    int i = 0;
    if (entries[i].name) {
        GASStringContext* savedContext = context;
        GASObject& object = *reinterpret_cast<GASObject*>(self + 0x10);
        do {
            unsigned char flags = 1;
            GASCFunctionObject* function = new GASCFunctionObject(savedContext, arg, entries[i].function);
            State state;
            state.FUN_00980BD0(function, 0);
            GASValue value;
            value.FUN_00982C80(&state);

            const char* name = entries[i].name;
            GASStringNode* entry = reinterpret_cast<StringInternView*>(&savedContext->global->m10)->Intern(name);
            ++entry->refCount;
            object.vfunction13(savedContext, &entry, &value, &flags);
            entry->Release();
            if (value.type >= 5)
                value.FUN_00983360();
            FUN_00980BF0(&state);
            ++i;
        } while (entries[i].name);
    }
}
