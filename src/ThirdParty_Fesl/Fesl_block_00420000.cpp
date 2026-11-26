#include <stdio.h>
#include <string.h>

typedef void (__thiscall *LogCall)(void*, const char*);
typedef void (__thiscall *NotifyCall)(void*, int, int);
extern void*** DAT_00C1D9E8;

class TagFieldOwner { public: int FUN_0041FC40(const char*); bool FUN_004202F0(const char*, void*, int); };
class FeslAllocator { public: virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual char* alloc(unsigned, int); virtual void free(char*, int); };
struct FeslLogVtable { void* pad[5]; void (__cdecl *log)(void*, int, const char*); };
struct FeslLog { FeslLogVtable* vtable; };
extern FeslAllocator* DAT_00c1d9e0;
extern FeslLog* DAT_00c1d9e8;
namespace DirtySDK { int __cdecl TagFieldGetString(int, char*, int, const char*); int __cdecl Base64Decode(int, char*, void*); }
// Decodes a named tag field into the supplied buffer.

struct UnnamedRecord {
    const char *unk0;
    const char *unk4;
    int unk8;
    bool FUN_00420780(const UnnamedRecord &other);
};
// Compares the strings and optional value of two records.

// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): Score 4, zero bytes differ; checker wrongly rejects FUN_0041FB90::FUN_0041FBE0 at 0x0041FBE0 because names_agree matches the class placeholder address 0x0041FB90 before the method address. Existing matched callee declares this exact class and method; no truthful rename is indicated. Initializing the return byte before copying fields fixed all register differences.
extern "C" int __cdecl printf(const char*, ...);
struct Allocator { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual char* alloc(unsigned, int); };
extern Allocator* DAT_00C1D9E0;
struct FUN_0041FB90 {
 int unk0, unk4; short unk8; char padA[2]; char* data; unsigned length; unsigned count; int unk18, unk1C; char pad20[12]; char unk2C; char pad2D[3]; char* chunkBegin; char* chunkEnd;
 char* FUN_0041FBE0(char*, unsigned);
};
struct Result { int unk0, unk4; char* unk8; unsigned unkC; char unk10; char pad11[7]; int unk18; short unk1C; };
// Copies fields and selects or allocates the string buffer.

typedef struct { void* unk0; void* unk4; unsigned (__thiscall *unk8)(void*); } ClockVtable;
extern struct { ClockVtable* unk0; } DAT_00BF1DD4;
typedef struct { int pad[20]; unsigned unk50; } FeslEntry;
typedef struct {
    int pad[7];
    unsigned unk1C;
    void FUN_004209F0(FeslEntry* entry, unsigned delay);
} FeslContext;
// Updates an entry delay and the earliest stored delay.

struct FeslThing { int pad[45]; int unkB4; };

struct FeslObject {
    int FUN_0041FC40(void*);
};
extern void* DAT_00BF1494;
namespace DirtySDK { int TagFieldGetNumber(int, int); }
// Looks up a tag field from the object, then parses its number.

struct Obj { int pad[7]; unsigned flags; };

struct FUN_00420B00_Arg {
    int pad[7];
    unsigned flags;
};

// From src/ThirdParty_Fesl/0x004202F0_FUN_004202F0.cpp
// FUNCTION: 0x004202F0
bool TagFieldOwner::FUN_004202F0(const char* key, void* out, int size) {
 if (!DAT_00c1d9e0) printf("no FESL allocator defined\n");
 unsigned n = ((unsigned)(size + 2) / 3) * 4 + 1;
 char* buf = DAT_00c1d9e0->alloc(n, 2);
 if (!buf) { DAT_00c1d9e8->vtable->log(DAT_00c1d9e8, 0, "--- out of memory\n"); return false; }
 int field = FUN_0041FC40(key);
 if (field) {
  DirtySDK::TagFieldGetString(field, buf, n, "");
  if (n & 1) {   DirtySDK::Base64Decode(((size + 2) / 3) * 4, buf, out); } else {   DirtySDK::Base64Decode(((size + 2) / 3) * 4, buf, out); }
  if (!DAT_00c1d9e0) printf("no FESL allocator defined\n");
  DAT_00c1d9e0->free(buf, 2);
  return true;
 }
 *buf = 0;
 if (!DAT_00c1d9e0) printf("no FESL allocator defined\n");
 DAT_00c1d9e0->free(buf, 2);
 return false;
}

// From src/ThirdParty_Fesl/0x00420780_FUN_00420780.cpp
// FUNCTION: 0x00420780
bool UnnamedRecord::FUN_00420780(const UnnamedRecord &other) {
    if (strcmp(unk0, other.unk0) != 0) return false;
    if (unk8) return unk8 == other.unk8;
    return strcmp(unk4, other.unk4) == 0;
}

// From src/ThirdParty_Fesl/0x00420820_FUN_00420820.cpp
// FUNCTION: 0x00420820
void __fastcall FUN_00420820(void* self)
{
    ((LogCall)(*DAT_00C1D9E8)[4])(DAT_00C1D9E8, "conn made\n");
    void*** object = *(void****)((char*)self + 0x33bc);
    ((NotifyCall)(*object)[2])(object, 3, 0);
}

// From src/ThirdParty_Fesl/0x004208C0_FUN_004208C0.cpp
// FUNCTION: 0x004208C0
unsigned char FUN_004208C0(Result* out, FUN_0041FB90* src) {
 unsigned char allocated = 0;
 out->unk0 = src->unk18; out->unk4 = src->unk1C;
 if (src->chunkBegin && src->chunkBegin != src->chunkEnd) {
  unsigned size = src->count;
  if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
  unsigned total = size + 1;
  out->unk8 = DAT_00C1D9E0->alloc(total, 2);
  src->FUN_0041FBE0(out->unk8, size);
  out->unk8[size] = 0;
  out->unkC = total;
  allocated = true;
 } else { out->unk8 = src->data; out->unkC = src->count + 1; }
 out->unk10 = src->unk2C; out->unk18 = src->unk4; out->unk1C = src->unk8;
 return allocated;
}

// From src/ThirdParty_Fesl/0x004209F0_FUN_004209F0.cpp
// FUNCTION: 0x004209F0
void FeslContext::FUN_004209F0(FeslEntry* entry, unsigned delay) {
    unsigned now = DAT_00BF1DD4.unk0->unk8(&DAT_00BF1DD4);
    entry->unk50 = now + delay;
    if (!unk1C || entry->unk50 < unk1C) unk1C = entry->unk50;
}

// From src/ThirdParty_Fesl/0x00420A60_FUN_00420A60.cpp
// FUNCTION: 0x00420A60
int __stdcall FUN_00420A60(int* object)
{
    return object[7];
}

// From src/ThirdParty_Fesl/0x00420A70_FUN_00420A70.cpp
// FUNCTION: 0x00420A70
int __stdcall FUN_00420A70(FeslThing* p, int unused) { return p->unkB4; }

// From src/ThirdParty_Fesl/0x00420A80_FUN_00420A80.cpp
// FUNCTION: 0x00420A80
int __stdcall FUN_00420A80(int unused, unsigned char enabled, int unused2)
{
    int result = 0;
    if (enabled != result)
        result = 0x40000000;
    return result;
}

// From src/ThirdParty_Fesl/0x00420A90_FUN_00420A90.cpp
// FUNCTION: 0x00420A90
int __stdcall FUN_00420A90(void* param_1) {
    FeslObject* obj = static_cast<FeslObject*>(param_1);
    int value = obj->FUN_0041FC40(DAT_00BF1494);
    if (value)
        return DirtySDK::TagFieldGetNumber(value, 0);
    return 0;
}

// From src/ThirdParty_Fesl/0x00420AC0_FUN_00420AC0.cpp
// FUNCTION: 0x00420AC0
unsigned __stdcall FUN_00420AC0(Obj* p) {
    unsigned value = p->flags;
    unsigned mask = (value & 0x40000000u) ? 0xffffffffu : 0u;
    mask = ~mask;
    return mask & value;
}

// From src/ThirdParty_Fesl/0x00420AE0_FUN_00420AE0.cpp
// FUNCTION: 0x00420AE0
int __stdcall FUN_00420AE0(void* param_1, char param_2, int param_3)
{
    int value = *(int*)((char*)param_1 + 0x1c);
    if (value == 0 && param_2 != 0)
        value = 0x40000000;
    return value;
}

// From src/ThirdParty_Fesl/0x00420B00_FUN_00420B00.cpp
// FUNCTION: 0x00420B00
unsigned __stdcall FUN_00420B00(FUN_00420B00_Arg* param_1)
{
    return param_1->flags >> 30 & 1;
}
