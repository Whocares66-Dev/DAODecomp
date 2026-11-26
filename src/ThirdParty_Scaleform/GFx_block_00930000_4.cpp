#include <math.h>
#include <string.h>

#pragma pack(push, 4)
struct State {
    unsigned char type;
    char pad1[3];
    State* state;
    int unk8[4];
    int unk18;
    int unk1c;
    unsigned position;
    double FUN_00983A20(int);
    void FUN_00983360();
};
#pragma pack(pop)
char* __fastcall FUN_00983430(State*, void*, unsigned);
// Computes the cosine of an argument and stores it in the result value.

#pragma pack(push, 1)
struct Value { unsigned char kind; char pad[3]; double value; void FUN_00983360(); };
#pragma pack(pop)
struct Holder { char pad0[4]; Value* value; char pad8[0x10]; void* source; };
int __fastcall FUN_00930D10(char* object);
unsigned int __cdecl FUN_00931890(int value);
// Stores a random-like uint scaled to [0,1] as a double into a tagged value.

struct MemberVisitor {
    int unk0;
    struct {
        int unk0[4];
        struct {
            virtual void v0(); virtual void v1(); virtual void v2();
            virtual void v3(); virtual void v4(); virtual void v5();
            virtual void v6(); virtual void v7(); virtual void v8();
            virtual void v9(int, int, unsigned char);
        } unk10;
    } *unk4;
    int unk8;
    void FUN_009332A0(int a, int b, unsigned char flags);
};

// Forwards the visit with its low flag bit set.

struct RefObj { char* text; int unk4, unk8, refs; void FUN_009802B0(); __forceinline void Release() { if (--refs == 0) FUN_009802B0(); } };
struct FUN_009804B0Receiver { RefObj* FUN_009804B0(const char*); RefObj* FUN_009803E0(const char*, int); };
struct Context { int pad[4]; struct { RefObj* empty; int pad4[0x228/4]; FUN_009804B0Receiver receiver; __forceinline RefObj* Create(const char* p, unsigned n) { return receiver.FUN_009804B0(p + n + 1); } __forceinline RefObj* Create(const char* p, int n) { return receiver.FUN_009803E0(p,n); } } unk10; };
__forceinline bool FindSplit(RefObj** input, int& pos) {
 const char* text = (*input)->text;
 pos = -1;
 const char* p = strchr(text, ':');
 if (!p) p = strrchr(text, '.');
 if (!p) { if (!strrchr(text, '/')) return false; }
 else pos = p - text;
 return true;
}
// Splits a path into its prefix and suffix using a colon or period.

struct Logger {
    virtual void vf0();
    virtual void Log(int level, int msg, void* args);
};
struct Stub {
    Logger* GetDword_0x4();
};
unsigned int __fastcall FUN_00915B10(const unsigned int* value);

// Forwards a variadic message to the object's logger when enabled.

struct GFxActionLogger {
 virtual void Log();
 int unk4; char unk8, unk9, unkA, unkB; const char* unkC;
 GFxActionLogger(void* a, void* b);
};
typedef struct { void** vtable; char pad4[0xe0]; char unkE4, unkE5, unkE6, unkE7, unkE8; int FUN_00933EA0(); } UnkObject;
typedef struct { char* data; int FUN_0090EEA0(); } UnkString;
// Initializes action logging flags and selects the displayed filename.

// From src/ThirdParty_Scaleform/0x00930150_FUN_00930150.cpp
// FUNCTION: 0x00930150
void FUN_00930150(State* self) {
    typedef char* (__thiscall *Lookup)(State*, unsigned);
    double result = cos(((State*)((Lookup)FUN_00983430)(self, 0))->FUN_00983A20(self->unk18));
    State* state = self->state;
    if (state->type >= 5) state->FUN_00983360();
    state->type = 3;
    *(double*)&state->state = result;
}

// From src/ThirdParty_Scaleform/0x00931990_FUN_00931990.cpp
// FUNCTION: 0x00931990
void FUN_00931990(Holder* self) {
    unsigned int n = FUN_00931890(FUN_00930D10((char*)self->source));
    double d = (double)n / 4294967295.0;
    Value* v = self->value;
    if (v->kind >= 5) v->FUN_00983360();
    v->kind = 3;
    v->value = d;
}

// From src/ThirdParty_Scaleform/0x009332A0_FUN_009332A0.cpp
// FUNCTION: 0x009332A0
void MemberVisitor::FUN_009332A0(int a, int b, unsigned char flags)
{
    unk4->unk10.v9(unk8, a, flags | 1);
}

// From src/ThirdParty_Scaleform/0x00933870_FUN_00933870.cpp
// FUNCTION: 0x00933870
bool FUN_00933870(Context** context, RefObj** input, RefObj** prefix, RefObj** suffix) {
 int pos;
 if (!FindSplit(input, pos)) return false;
 RefObj* v;
 if (pos >= 0) {
  v = (*context)->unk10.Create((*input)->text, (unsigned)pos);
  v->refs += 2;
  (*suffix)->Release();
  *suffix = v;
  if (--v->refs == 0) v->FUN_009802B0();
 } else {
  v = (*context)->unk10.empty;
  ++v->refs;
  (*suffix)->Release();
  *suffix = v;
 }
 if (pos > 0 && (*input)->text[pos-1] == '/') --pos;
 if (pos >= 0) {
  v = (*context)->unk10.Create((*input)->text, pos);
  v->refs += 2;
  (*prefix)->Release();
  *prefix = v;
  if (--v->refs == 0) v->FUN_009802B0();
 } else {
  v = *input;
  ++v->refs;
  (*prefix)->Release();
  *prefix = v;
 }
 return true;
}

// From src/ThirdParty_Scaleform/0x00933CB0_FUN_00933CB0.cpp
// FUNCTION: 0x00933CB0
void FUN_00933CB0(Stub* s, int msg, ...)
{
    if ((unsigned char)FUN_00915B10((const unsigned int*)s)) {
        Logger* l = s->GetDword_0x4();
        if (l)
            l->Log(0x33, msg, (&msg) + 1);
    }
}

// From src/ThirdParty_Scaleform/0x00933F40_FUN_00933F40.cpp
// FUNCTION: 0x00933F40
GFxActionLogger::GFxActionLogger(void* a, void* b) {
 UnkObject* p = ((UnkObject* (__thiscall *)(void*))(*(void***)a)[16])(a);
 UnkString* s = (UnkString*)b;
 unk8 = p->unkE4;
 unk9 = p->unkE8 == 0;
 unkC = s->data + 12;
 void* q = ((void* (__thiscall *)(UnkObject*))p->vtable[1])(p);
 const char* name = ((const char* (__thiscall *)(void*))(*(void***)q)[11])(q);
 if (strcmp(s->data + 12, name) == 0) unkA = p->unkE5; else unkA = p->unkE6;
 unk4 = p->FUN_00933EA0();
 if (unkA && !p->unkE7) {
  int i = s->FUN_0090EEA0();
  while (i > 0) {
   if (unkC[i] == '/' || unkC[i] == '\\') { unkC += i + 1; break; }
   --i;
  }
 }
}
