#include <math.h>
#include <string.h>
#include <stddef.h>
#include <stdarg.h>

struct Value { double FUN_00983A20(unsigned value); void FUN_00983360(); };
struct State {
 int unk0;
 unsigned char* target;
 int pad8[4];
 unsigned index;
 char* FUN_00983430(unsigned offset);
};
// Calculates atan of a value and stores it in the context's buffer.

struct MemberVisitor {
    virtual void Visit();
    void* unk4;
    void* unk8;
    MemberVisitor(void*, void*);
};

// Initializes a visitor and invokes the supplied object's callback when present.

struct GFxLogTarget { virtual void unk0(); virtual void Log(int, const char*, va_list); };
struct GFxLogState { int unk0; GFxLogTarget* target; char unk8[2]; char unkA; char unkB; const char* unkC; };
class GFxHolder { public: char pad0[0xa4]; GFxLogState* state; GFxLogTarget* Forward(); };
int __cdecl FUN_0090B0D0(char*, size_t, const char*, ...);
// Forwards a warning to the configured log target, adding the context when present.

struct Source;
struct Object;
struct Target { void FUN_00983EA0(Source*); };
struct GASValue { void FUN_00984200(Object*); };
struct Holder09333B0 { char* ptr; char flag; char pad[7]; char* GetOffset(); };
char* Holder09333B0::GetOffset() { if (flag) { if (ptr) return ptr + 0x10; } else if (ptr) return ptr + 0x6c; return 0; }
struct Interface;
struct ContextVtable { char pad[0x290]; Object* unk290; };
struct Context { ContextVtable* vtable; };
struct InterfaceVtable { void* p0; void* p4; int (__thiscall *type)(Interface*); void* pad[8]; bool (__thiscall *test)(Interface*, Context*, int, int); };
struct Interface { InterfaceVtable* vtable; };
struct Source { char pad[0x6c]; Interface iface; };
struct Object { char pad[0x10]; Interface iface; };
struct List { Holder09333B0* items; int count; };
struct FUN_00933730_Class { char pad[0x74]; Source* source; Context context; bool FUN_00933730(int, GASValue*, List*); };
// Searches the list and fallback objects for a matching interface.

class GMemory {
public:
    static void* __stdcall Alloc(unsigned size);
    static void* __stdcall Realloc(void* ptr, unsigned size);
    static void __stdcall Free(void* ptr);
};

struct ArrayData {
    void* data;
    unsigned unk4;
    unsigned unk8;
};

// Resizes an eight-byte element buffer subject to its capacity flags.

class Stub {
public:
    virtual void unused();
    virtual void invoke(int, int, int*);
    Stub* GetDword_0x4();
};

// Invokes the wrapped object's second virtual method when present.

struct Logger {
    virtual void vf0();
    virtual void Log(int level, int msg, void* args);
};
struct GThread {
    bool GetExitFlag() const;
    Logger* GetDword_0x4();
};

// Forwards a message and its arguments through the object at offset 4 when enabled.

struct RefCounted { int pad0; int unk4; int unk8; int refs; };
struct FUN_00980E00_T { void FUN_00980E00(const void* src, int zero); };
struct FUN_00933D40_T {
    int unk0;
    RefCounted* unk4;
    int unk8;
    FUN_00933D40_T* FUN_00933D40(const int* src);
};
// Forwards a referenced payload into the embedded object at +8.

// Finds an element in a segmented sequence by its reverse index.
struct FUN_00933D90_Context {
    int pad00[2];
    char* unk08;
    char* unk0C;
    int pad10[2];
    char** unk18;
    unsigned int unk1C;
    char* FUN_00933D90(unsigned int index);
};

struct Array { int begin; int end; int pad8[2]; char** values; unsigned count; };
struct Inner { int pad0[2]; Array array; };
struct FUN_00933DD0_this {
    int pad0[8]; Inner* inner; int pad24; unsigned index;
    char* FUN_00933DD0(unsigned value);
};
// Returns the indexed entry in a segmented array after subtracting the argument.

struct State32 {
    volatile int unk0;
    volatile unsigned char unk4;
    volatile unsigned char unk5;
    unsigned char pad6[2];
    volatile float unk8;
    volatile float unkC;
    volatile float unk10;
    volatile float unk14;
    volatile float unk18;
    volatile float unk1C;
    State32();
};

// From src/ThirdParty_Scaleform/0x009300B0_FUN_009300B0.cpp
// FUNCTION: 0x009300B0
void FUN_009300B0(State* self) {
    double result = atan(((Value*)self->FUN_00983430(0))->FUN_00983A20(self->index));
    unsigned char* target = self->target;
    if (*target >= 5) {
        ((Value*)target)->FUN_00983360();
    }
    *target = 3;
    *(volatile double*)(target + 4) = result;
}

// From src/ThirdParty_Scaleform/0x00933270_FUN_00933270.cpp
// FUNCTION: 0x00933270
MemberVisitor::MemberVisitor(void* a, void* b) {
    if (b) {
        void** table = *(void***)((char*)b + 8);
        ((void (__thiscall *)(void*))table[0])(b);
    }
    unk4 = b;
    unk8 = a;
}

// From src/ThirdParty_Scaleform/0x00933510_FUN_00933510.cpp
// FUNCTION: 0x00933510
void FUN_00933510(GFxHolder* holder, const char* text, ...) {
    char buffer[256];
    va_list args;
    va_start(args, text);
    GFxLogState* state = holder->state;
    if (state) {
        if (state->target) {
            if (state->unkA) {
                strcpy_s(buffer, 256, text);
                if (buffer[strlen(buffer)-1] == '\n') buffer[strlen(buffer)-1] = 0;
                FUN_0090B0D0(buffer, 256, "%s : %s\n", buffer, state->unkC);
                state->target->Log(0x21, buffer, args);
            } else state->target->Log(0x21, text, args);
        }
    } else if (holder->Forward()) holder->Forward()->Log(0x21, text, args);
    va_end(args);
}

// From src/ThirdParty_Scaleform/0x00933730_FUN_00933730.cpp
// FUNCTION: 0x00933730
bool FUN_00933730_Class::FUN_00933730(int arg, GASValue* result, List* list) {
 if (!result) return false;
 if (list) {
  for (int i = list->count - 1; i >= 0; --i) {
   Interface* p = (Interface*)list->items[i].GetOffset();
   if (p && p->vtable->test(p, &context, arg, 0)) {
    switch (p->vtable->type(p)) {
    case 2: case 3: case 4: case 5:
     ((Target*)result)->FUN_00983EA0((Source*)((char*)p - 0x6c)); break;
    default: result->FUN_00984200((Object*)((char*)p - 0x10)); break;
    }
    return true;
   }

  }
 }
 if (source) {
  if (source->iface.vtable->test(&source->iface, &context, arg, 0)) {
   ((Target*)result)->FUN_00983EA0(source);
   return true;
  }
  Object* object = context.vtable->unk290;
  if (object && object->iface.vtable->test(&object->iface, &context, arg, 0)) {
   result->FUN_00984200(object);
   return true;
  }
 }
 return false;
}

// From src/ThirdParty_Scaleform/0x00933B10_FUN_00933B10.cpp
// FUNCTION: 0x00933B10
void __fastcall FUN_00933B10(ArrayData* self, void*, volatile unsigned requested) {
    const unsigned packed = self->unk8;
    unsigned count = requested;
    unsigned flags = packed >> 30;
    if (flags) {
        if ((unsigned char)(flags >> 1) & 1) {
            if (count < (packed & 0x3fffffff)) return;
        }
        if ((flags & 1) && !count) return;
    }
    self->unk8 = (packed & 0xc0000000) | count;
    if (!count) {
        if (self->data) GMemory::Free(self->data);
        self->data = 0;
    } else if (self->data) {
        self->data = GMemory::Realloc(self->data, count * 8);
    } else {
        unsigned size = count * 8;
        self->data = GMemory::Alloc(size);
        memset(self->data, 0, size);
    }
}

// From src/ThirdParty_Scaleform/0x00933C40_FUN_00933C40.cpp
// FUNCTION: 0x00933C40
void FUN_0090CDB0(Stub* object, int value, int extra)
{
    Stub* target = object->GetDword_0x4();
    if (target)
        target->invoke(16, value, &extra);
}

// From src/ThirdParty_Scaleform/0x00933C70_FUN_00933C70.cpp
// FUNCTION: 0x00933C70
void FUN_009470E0(GThread* thread, int msg, ...)
{
    if (thread->GetExitFlag()) {
        Logger* logger = thread->GetDword_0x4();
        if (logger)
            logger->Log(0x40, msg, (&msg) + 1);
    }
}

// From src/ThirdParty_Scaleform/0x00933CF0_FUN_00933CF0.cpp
// FUNCTION: 0x00933CF0
void __cdecl FUN_00933CF0(int* p, int arg, int value)
{
    int* base = p ? p - 7 : 0;
    int* adjusted = base + 7;
    int* object = adjusted ? adjusted - 7 : 0;
    unsigned char enabled = (unsigned char)((unsigned)object[8] >> 1) & 1;
    if (enabled) {
        int* handler = *(int**)(base[6] + 0x14);
        if (handler) {
            typedef void (__thiscall *Callback)(int*, int, int, int*);
            ((Callback*)*handler)[1](handler, 0x33, arg, &value);
        }
    }
}

// From src/ThirdParty_Scaleform/0x00933D40_FUN_00933D40.cpp
// FUNCTION: 0x00933D40
FUN_00933D40_T* FUN_00933D40_T::FUN_00933D40(const int* src) {
    unk0 = src[0];
    unk4 = (RefCounted*)src[1];
    ++unk4->refs;
    ((FUN_00980E00_T*)&unk8)->FUN_00980E00(src + 2, 0);
    return this;
}

// From src/ThirdParty_Scaleform/0x00933D90_FUN_00933D90.cpp
// FUNCTION: 0x00933D90
char* FUN_00933D90_Context::FUN_00933D90(unsigned int index) {
    char* result = 0;
    unsigned int limit = ((unk08 - unk0C) >> 4) + (unk1C - 1) * 32;
    if (index <= limit) {
        unsigned int offset = limit - index;
        result = unk18[offset >> 5] + (offset & 31) * 16;
    }
    return result;
}

// From src/ThirdParty_Scaleform/0x00933DD0_FUN_00933DD0.cpp
// FUNCTION: 0x00933DD0
char* FUN_00933DD0_this::FUN_00933DD0(unsigned value)
{
    unsigned index = this->index - value;
    Array* a = &inner->array;
    unsigned limit = ((a->begin - a->end) >> 4) + (a->count - 1) * 32;
    char* result = 0;
    if (index <= limit)
        result = a->values[index >> 5] + (index & 31) * 16;
    return result;
}

// From src/ThirdParty_Scaleform/0x00933F10_FUN_00933F10.cpp
// FUNCTION: 0x00933F10
State32::State32() {
    unk0 = 0;
    unk4 = 0;
    unk5 = 0;
    unkC = 0.0f;
    unk8 = 0.0f;
    unk14 = 0.0f;
    unk10 = 0.0f;
    unk1C = 0.0f;
    unk18 = 0.0f;
}
