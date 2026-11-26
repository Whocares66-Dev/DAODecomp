#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include <stdio.h>

extern int DAT_00AE1BA4;
extern "C" void* DAT_00ae16d4[];
extern unsigned int DAT_00c1da1c;
extern void* DAT_00c1da18;
extern void* DAT_00bf1dec;
int __cdecl atexit(void (__cdecl *func)(void));
void __cdecl FUN_00ad5350(void);

extern "C" int printf(const char*, ...);
struct FeslAllocator {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* Alloc(int size, int flags);
};
extern FeslAllocator* DAT_00C1D9E0;
struct FeslObjBase {
    virtual void f0();
    int a, b;
    FeslObjBase() : a(0), b(0) {}
};
struct FeslObj : FeslObjBase {
    virtual void f0();
};
struct Holder {
    void FUN_0041F4A0(FeslObj* o);
    void FUN_00424340();
};
static __forceinline void* FeslAlloc(int n)
{
    if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0) return DAT_00C1D9E0->Alloc(n, 0);
    return malloc(n);
}
inline void* operator new(size_t, void* p) { return p; }
// Allocates and initializes an object before passing it to the receiving object.

struct FeslObject2 { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual unsigned f12(); };
struct FeslObject1 { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual FeslObject2* f5(); };
extern FeslObject1* DAT_00C1DA08;
struct Node { int size; int used; };
struct FeslBlockList { void FUN_0041FA20(size_t); };
void __fastcall FUN_0041FB30(int*);
namespace DirtySDK { int __cdecl TagFieldSetString(void*, int, const char*, const char*); }
struct FeslObject {
 char pad0[12]; void* unkC; int unk10; int unk14; char pad18[8]; int unk20; char pad24[12]; int unk30; Node* unk34; int unk38;
 unsigned FUN_0041F9C0(unsigned, unsigned);
 int FUN_004244D0(unsigned, unsigned);
 void FUN_00424690(const char*, const char*);
};
// Writes a string field, growing the backing block as needed.

struct FeslBufferOwner {
    char pad0[4]; char text[128]; int pad84; int unk88; int unk8C;
    void Set(const char*, int, int);
};

struct FUN_004258F0 {
    unsigned* first;
    int unk4;
    unsigned* buffer;
    unsigned* end;
    unsigned capacity;
    FUN_004258F0(int param_1);
};

// Initializes an array-like buffer and links its 0x1c-byte records.

void* __stdcall FUN_00421550(size_t);
void __fastcall FUN_00425940(char**);
typedef void* (__thiscall *Allocate)(char**, size_t);
template<class T> __forceinline const T& maxval(const T& a, const T& b) { return a < b ? b : a; }
__forceinline char* copyRange(const char* first, const char* last, char* out) { memmove(out, first, last-first); return out+(last-first); }
// Appends a range of characters to the buffer.

struct FeslRecord { int data[23]; };
// Copies a range of 92-byte records to the destination when it is non-null.

class TagFieldOwner { public: int FUN_0041FC40(const char*); __int64 FUN_00424630(const char*, __int64); };
namespace DirtySDK { void __cdecl TagFieldGetString(int, char*, int, const char*); }
struct UserInfo { char name[64]; char unk40[16]; __int64 unk50, unk58, unk60; };
typedef struct { unsigned count; TagFieldOwner* owner; bool FUN_00425C60(unsigned, UserInfo*); } FeslState;
// Reads a user's name, identifiers and namespace from tag fields.

// Forwards to 0x00422500 with a zero fourth argument; the class of both is unknown (the exe's caller passes it in ecx).
class FUN_00425DA0_Class {
public:
    void FUN_00422500(void* param, int index, void* data, int count);
    void FUN_00425DA0(void* param, int index, void* data);
};

namespace Graphics {
class MaterialParameterBlock {
public:
    void WriteParameter(void* param, void* src, unsigned int bytes);
    void WriteFloatParameter(void* param, void* src);
};
}

struct TagObject { int Find(void* buffer); };
struct FeslThing { int pad0[2]; const char* unk8; int pad0C[7]; const char* unk28; int pad2C[7]; TagObject* unk48; int FUN_00425DE0(const char*, int); };
extern const char DAT_00AE1A84[];
namespace DirtySDK { int __cdecl TagFieldGetNumber(int value, int fallback); }

// From src/ThirdParty_Fesl/0x00424340_FUN_00424340.cpp
// FUNCTION: 0x00424340
void Holder::FUN_00424340()
{
    void* mem = FeslAlloc(12);
    FUN_0041F4A0(mem ? new (mem) FeslObj : 0);
}

// From src/ThirdParty_Fesl/0x00424690_FUN_00424690.cpp
// FUNCTION: 0x00424690
void FeslObject::FUN_00424690(const char* key, const char* value) {
 if (!unk30 && unk38) {
  int n = DirtySDK::TagFieldSetString(unkC, unk10, key, value);
  if (n < 0) unk20 = -100; else unk14 = n;
  return;
 }
 if (!key) { unk20 = 21; return; }
 unsigned size = value ? strlen(value) : strlen(key) + 32;
 int offset = FUN_004244D0(size, (unsigned)key);
 int n = DirtySDK::TagFieldSetString(unkC, unk34->size, key, value ? value : "");
 if (n < 0) {
  unsigned grow = FUN_0041F9C0(offset, size);
  do {
   ((FeslBlockList*)this)->FUN_0041FA20(grow);
   n = DirtySDK::TagFieldSetString(unkC, unk34->size, key, value ? value : "");
   if (n >= 0) break;
   FUN_0041FB30((int*)this);
   grow += DAT_00C1DA08->f5()->f12();
  } while (true);
 }
 unk14 += n - unk34->used;
 unk34->used = n;
}

// From src/ThirdParty_Fesl/0x00425580_FUN_00425580.cpp
// FUNCTION: 0x00425580
void __fastcall FUN_00425580(unsigned char* self)
{
    self[4] = 0;
    *(int*)(self + 0x88) = 0;
    *(int*)(self + 0x8c) = 0;
    *(int*)(self + 0x90) = 0;
    *(int*)(self + 0x94) = 0;
    self[0xb8] = 0;
    self[0xdd] = 0;
    *(int*)(self + 0x9c) = 0;
    *(int*)(self + 0xa0) = 0;
    *(int*)(self + 0xa4) = 0;
    self[0xa8] = 0;
    *(int*)self = (int)&DAT_00AE1BA4;
}

// From src/ThirdParty_Fesl/0x004255D0_FUN_004255D0.cpp
// FUNCTION: 0x004255D0
void FeslBufferOwner::Set(const char* source, int a, int b)
{
    if (text[0] == 0) {
        if (source == 0) text[0] = 0;
        else strncpy(text, source, 0x80);
    }
    if ((unk88 | unk8C) == 0) { unk88 = a; unk8C = b; }
}

// From src/ThirdParty_Fesl/0x004258F0_FUN_004258F0.cpp
// FUNCTION: 0x004258F0
FUN_004258F0::FUN_004258F0(int param_1) {
    unsigned* p = (unsigned*)((param_1 + 3) & 0xfffffffc);
    first = p;
    while (p < (unsigned*)(param_1 + 0x364)) {
        *p = (unsigned)(p + 7);
        p += 7;
    }
    *p = 0;
    buffer = (unsigned*)param_1;
    end = (unsigned*)(param_1 + 0x380);
    capacity = 0x1c;
}

// From src/ThirdParty_Fesl/0x00425AB0_FUN_00425AB0.cpp
// FUNCTION: 0x00425AB0
char** __fastcall FUN_00425AB0(char** self, void*, const char* first, const char* last) {
 if (first != last) {
  size_t count = last - first;
  size_t length = self[1] - self[0];
  size_t capacity = self[2] - self[0] - 1;
  if (length + count > capacity) {
   size_t needed = length + count;
   size_t grown = capacity > 8 ? capacity * 2 : 8;
   size_t n = maxval(grown, needed) + 1;
   char* dst = (char*)((Allocate)FUN_00421550)(self, n);
   char* end = copyRange(self[0],self[1],dst);
   end = copyRange(first,last,end);
   *end = 0;
   FUN_00425940(self);
   self[0] = dst;
   self[2] = dst + n;
   self[1] = end;
  } else {
   copyRange(first+1,last,self[1]+1);
   self[1][count] = 0;
   *self[1] = *first;
   self[1] += count;
  }
 }
 return self;
}

// From src/ThirdParty_Fesl/0x00425BC0_FUN_00425BC0.cpp
// FUNCTION: 0x00425BC0
FeslRecord** FUN_00425BC0(FeslRecord** out, FeslRecord* first, FeslRecord* last, FeslRecord* dest)
{
    *out = dest;
    if (first != last) {
        do {
            if (dest) *dest = *first;
            ++first;
            ++dest;
        } while (first != last);
        *out = dest;
    }
    return out;
}

// From src/ThirdParty_Fesl/0x00425C00_FUN_00425C00.cpp
// FUNCTION: 0x00425C00
void* FUN_00425C00(void)
{
    if ((DAT_00c1da1c & 1) == 0) {
        DAT_00c1da1c = DAT_00c1da1c | 1;
        DAT_00c1da18 = DAT_00ae16d4;
        atexit(FUN_00ad5350);
    }
    return DAT_00bf1dec;
}

// From src/ThirdParty_Fesl/0x00425C60_FUN_00425C60.cpp
// FUNCTION: 0x00425C60
bool FeslState::FUN_00425C60(unsigned index, UserInfo* out) {
 int buffer[16]; char* key = (char*)buffer;
 if (!out || index >= count) return false;
 sprintf(key,"userInfo.%i.userName",index);
 TagFieldOwner* obj = owner;
 int value = obj->FUN_0041FC40(key);
 if (value) DirtySDK::TagFieldGetString(value,out->name,64,""); else out->name[0]=0;
 sprintf(key,"userInfo.%i.userId",index);
 out->unk50=owner->FUN_00424630(key,0);
 sprintf(key,"userInfo.%i.masterUserId",index);
 obj=owner; out->unk58=obj->FUN_00424630(key,0);
 sprintf(key,"userInfo.%i.xuid",index);
 out->unk60=owner->FUN_00424630(key,0);
 sprintf(key,"userInfo.%i.namespace",index);
 obj=owner;
 char* ns=out->unk40;
 value=obj->FUN_0041FC40(key);
 if (value) DirtySDK::TagFieldGetString(value,ns,16,""); else ns[0]=0;
 return true;
}

// From src/ThirdParty_Fesl/0x00425DA0_FUN_00425DA0.cpp
// FUNCTION: 0x00425DA0
void FUN_00425DA0_Class::FUN_00425DA0(void* param, int index, void* data)
{
    FUN_00422500(param, index, data, 0);
}

// From src/ThirdParty_Fesl/0x00425DC0_FUN_00425DC0.cpp
// FUNCTION: 0x00425DC0
void Graphics::MaterialParameterBlock::WriteFloatParameter(void* param, void* src)
{
    WriteParameter(param, src, 0);
}

// From src/ThirdParty_Fesl/0x00425DE0_FUN_00425DE0.cpp
// FUNCTION: 0x00425DE0
int FeslThing::FUN_00425DE0(const char* field, int fallback)
{
    int buffer[32];
    const char* suffix = unk8;
    const char* prefix = unk28;
    _snprintf((char*)buffer, 0x80, DAT_00AE1A84, &unk28, field, &unk8);
    TagObject* object = unk48;
    int value = object->Find(buffer);
    if (value) return DirtySDK::TagFieldGetNumber(value, fallback);
    return fallback;
}
