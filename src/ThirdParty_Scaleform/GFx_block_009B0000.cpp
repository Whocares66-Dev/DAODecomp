#include "gfx/GRefCount.h"
#include <windows.h>
#include "GFxResource.h"  // verified class header (tools/adopt.py)
#include <string.h>
#include <stddef.h>

extern double DAT_00B50E7C;
extern const double DAT_00B50E74;

class ScaleformWrapper { public: void FUN_0099ED30(int); };
struct Ref { int unk0; ScaleformWrapper* unk4; int unk8; struct Shared* unkC; int unk10; GFxResource* unk14; GFxResource* unk18; };
struct Shared { int unk0, unk4; LONG unk8; };
struct Entry { short unk0, unk2, unk4; unsigned short flags; };
struct Object { int unk0, unk4; void** unk8; };
// Releases resources described by the flag entries and advances the accompanying pointers.

template<class T>
class GArrayDataBase {
public:
    T* data;
    unsigned int size;
    void Resize(unsigned int newSize);
    void Insert(unsigned int index, const T* value);
};

struct DataInit { char data[0x64]; DataInit(); };
void* __fastcall FUN_009CED80(void*);
// Initializes a Scaleform data structure and its embedded blocks.

int __cdecl FUN_0090B0D0(char*, size_t, const char*, ...);
struct RCPtr { char* data; void FUN_0090F6E0(const char*); };
// Formats an integer in the requested radix and assigns the result.

class GASNumberObject {
public:
    char pad0[0x30];
    double value;
    float FUN_00983A20(int value);
    void vfunction2(int a, GASNumberObject* b);
};

struct ScaleformObject {
    int pad0[12];
    double unk30;
    void FUN_009B2FF0(int param1, int param2);
};
int FUN_009B2E20(double value, int param1, int param2);

struct State {
    unsigned int values[8];
    unsigned int state;
    unsigned int index;
};

// Advances the ring index and updates its selected value.

struct Context {
    void Run();
};
extern Context DAT_C3FBE4;

// From src/ThirdParty_Scaleform/0x009B03A0_FUN_009B03A0.cpp
// FUNCTION: 0x009B03A0
void FUN_009B03A0(Entry* entries, unsigned count, void** values) {
 if (count > 0) {
  unsigned short* flagPtr = &entries->flags;
  unsigned remaining = count;
  do {
   unsigned short flags = *flagPtr;
   unsigned char bit14 = (unsigned char)(flags >> 14);
   if (bit14 & 1) {
    unsigned char bit13 = (unsigned char)(flags >> 13);
    if (bit13 & 1) {
     Ref* p = (Ref*)*values;
     if (--p->unk0 == 0) {
      if (p->unk4) p->unk4->FUN_0099ED30((int)p);
      if (p->unk18) p->unk18->Release();
      if (p->unk14) p->unk14->Release();
      Shared* s = p->unkC;
      if (InterlockedExchangeAdd(&s->unk8, -1) - 1 == 0) GMemory::Free(s);
      GMemory::Free(p);
     }
     ++values;
    }
    flags = *flagPtr;
    unsigned char bit12 = (unsigned char)(flags >> 12);
    if (bit12 & 1) ++values;
    unsigned char bit11 = (unsigned char)(flags >> 11);
    if (bit11 & 1) {
     Object* p = (Object*)*values;
     ((void (__fastcall *)(Object*, int))p->unk8[1])(p, 0);
     ++values;
    }
   }
   flagPtr += 4;
  } while (--remaining);
 }
}

// From src/ThirdParty_Scaleform/0x009B06C0_FUN_009B06C0.cpp
// FUNCTION: 0x009B06C0
template<>
void GArrayDataBase<int>::Insert(unsigned int index, const int* value)
{
    Resize(size + 1);
    if (index < size - 1) {
        memmove(data + index + 1, data + index, (size - index) * sizeof(int) - sizeof(int));
    }
    int* p = data + index;
    if (p != 0)
        *p = *value;
}

// From src/ThirdParty_Scaleform/0x009B28A0_FUN_009B28A0.cpp
// FUNCTION: 0x009B28A0
void* __fastcall FUN_009B28A0(char* p, void*) {
    *(int*)(p+0)=0; *(int*)(p+4)=0; *(int*)(p+8)=0;
    ((DataInit*)(p+0x14))->DataInit::DataInit();
    *(int*)(p+0x78)=0; *(short*)(p+0x7c)=0;
    p[0x7e]=0; p[0x7f]=0; p[0x80]=0; p[0x81]=0; p[0x82]=0; p[0x83]=0;
    *(int*)(p+0x84)=0; *(short*)(p+0x88)=0;
    p[0x8a]=0; p[0x8b]=0; p[0x8c]=0; p[0x8d]=0; p[0x8e]=0; p[0x8f]=0;
    *(volatile int*)(p+0x90)=0; *(short*)(p+0x94)=0; *(short*)(p+0x96)=0;
    FUN_009CED80(p+0x98);
    *(volatile int*)(p+0xc4)=0; *(volatile int*)(p+0x9c)=-1;
    *(volatile float*)(p+0x18)=0.0f; *(volatile float*)(p+0x1c)=0.0f;
    float f=0.0f; f+=f;
    *(volatile float*)(p+0x20)=f; *(volatile float*)(p+0x24)=f;
    *(volatile int*)(p+0xc8)=-1; *(volatile int*)(p+0xc)=0; *(volatile int*)(p+0x10)=0;
    return p;
}

// From src/ThirdParty_Scaleform/0x009B2A10_FUN_009B2A10.cpp
// FUNCTION: 0x009B2A10
bool FUN_009B2A10(double value) { return memcmp(&value, &DAT_00B50E7C, 8) == 0; }

// From src/ThirdParty_Scaleform/0x009B2AB0_FUN_009B2AB0.cpp
// FUNCTION: 0x009B2AB0
bool FUN_009B2AB0(double value) {
    return memcmp(&value, &DAT_00B50E74, 8) == 0;
}

// From src/ThirdParty_Scaleform/0x009B2B50_FUN_009B2B50.cpp
// FUNCTION: 0x009B2B50
char* __cdecl FUN_009B2B50(unsigned value, RCPtr* result, int radix) {
    char buffer[129];
    char* text = buffer;
    switch (radix) {
    case 2: {
        unsigned mask = 1;
        char* p = buffer + 128;
        *p = 0;
        text = 0;
        for (int i = 32; i; --i) {
            --p;
            if (value & mask) { *p = '1'; text = p; }
            else *p = '0';
            if (!(mask <<= 1)) mask = 1;
        }
        if (!text) text = buffer + 127;
        break;
    }
    case 8: FUN_0090B0D0(buffer, 129, "%o", value); break;
    case 16: FUN_0090B0D0(buffer, 129, "%x", value); break;
    default: FUN_0090B0D0(text, 129, "%d", value); break;
    }
    result->FUN_0090F6E0(text);
    return result->data + 12;
}

// From src/ThirdParty_Scaleform/0x009B2C60_FUN_009B2C60.cpp
// FUNCTION: 0x009B2C60
void GASNumberObject::vfunction2(int a, GASNumberObject* b)
{
    value = b->FUN_00983A20(a);
}

// From src/ThirdParty_Scaleform/0x009B2FF0_FUN_009B2FF0.cpp
// FUNCTION: 0x009B2FF0
void ScaleformObject::FUN_009B2FF0(int param1, int param2)
{
    FUN_009B2E20(unk30, param1, param2);
}

// From src/ThirdParty_Scaleform/0x009B3AB0_FUN_009B3AB0.cpp
// FUNCTION: 0x009B3AB0
unsigned int __fastcall FUN_009B3AB0(State* self) {
    self->index = (self->index + 1) & 7;
    unsigned long long value = (unsigned long long)self->values[self->index] * 0x2ab5245eULL + self->state;
    unsigned int sum = (unsigned int)(value >> 32) + (unsigned int)value;
    unsigned int high = (unsigned int)(value >> 32);
    self->state = high;
    if (sum < high) {
        ++sum;
        ++self->state;
    }
    unsigned int result = -2 - sum;
    self->values[self->index] = result;
    return result;
}

// From src/ThirdParty_Scaleform/0x009B3B00_FUN_009B3B00.cpp
// FUNCTION: 0x009B3B00
void FUN_009B3B00() {
    DAT_C3FBE4.Run();
}

// From src/ThirdParty_Scaleform/0x009B3B40_FUN_009B3B40.cpp
// FUNCTION: 0x009B3B40
void __fastcall FUN_009B3B40(void* object)
{
    *(int*)((char*)object + 0x640) = 0;
    *(int*)((char*)object + 0x644) = 0;
    *(int*)((char*)object + 0x648) = 0;
    memset(object, 0, 0x640);
}
