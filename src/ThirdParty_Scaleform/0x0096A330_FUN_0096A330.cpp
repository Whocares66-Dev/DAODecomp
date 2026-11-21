#include <string.h>

namespace GMemory {
    void* __stdcall Alloc(unsigned size);
}

struct GASEnv {
    unsigned* unk0;
};

struct GASCFunctionObject {
    unsigned unk0, unk4, unk8;
    int padC[10];

    __forceinline void* operator new(unsigned size) {
        GASCFunctionObject* object = static_cast<GASCFunctionObject*>(GMemory::Alloc(size));
        if (object) {
            object->unk4 = 0x56471e89;
            object->unk8 = 0x9fe1234a;
        }
        return object;
    }

    GASCFunctionObject(GASEnv*, int, int*) throw();
};

struct RefObj {
    int unk0, unk4, unk8, refCount;
    void FUN_009802B0();
};

RefObj* __fastcall FUN_00980310(unsigned**, void*, const char*, int, unsigned);
typedef RefObj* (__thiscall *InternString)(unsigned**, const char*, int, unsigned);

struct State {
    GASCFunctionObject* function;
    void* unk4;
    unsigned char unk8;
    void FUN_00980BD0(GASCFunctionObject*, unsigned char);
};

void __fastcall FUN_00980BF0(State*);

struct GASValue {
    unsigned char type;
    int pad4[3];
    void FUN_00983360();
    void* FUN_00982C80(State*);
};

struct GASMovieClipObject {
    bool vfunction13(GASEnv*, RefObj**, GASValue*, unsigned char*);
};

struct Pair {
    const char* name;
    int* fn;
};

// Registers each named native function on the movie clip until the table's null terminator.
// FUNCTION: 0x0096A330
void __fastcall FUN_0096A330(char* self, void*, GASEnv* env, Pair* table, int arg) {
    int i = 0;
    if (table[i].name) {
        GASEnv* environment = env;
        do {
            unsigned char flags = 1;
            GASCFunctionObject* function = new GASCFunctionObject(environment, arg, table[i].fn);
            State state;
            state.FUN_00980BD0(function, 0);
            GASValue value;
            value.FUN_00982C80(&state);

            const char* name = table[i].name;
            unsigned** context = (unsigned**)((char*)environment->unk0 + 0x10);
            RefObj* entry = ((InternString)FUN_00980310)(
                (unsigned**)((char*)context + 0x22c), name, strlen(name), 0);
            ++entry->refCount;
            ((GASMovieClipObject*)(self + 0x10))->vfunction13(environment, &entry, &value, &flags);

            RefObj* ref = entry;
            --ref->refCount;
            if (ref->refCount == 0)
                ref->FUN_009802B0();
            if (value.type >= 5)
                value.FUN_00983360();
            FUN_00980BF0(&state);
            ++i;
        } while (table[i].name);
    }
}
