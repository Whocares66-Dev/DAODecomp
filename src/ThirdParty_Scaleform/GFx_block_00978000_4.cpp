#include "gfx/GRefCount.h"
#include "GFxImageFileInfoKeyData.h"
#include "GFxResourceData/DataInterface.h"
#include <stddef.h>
#include <string.h>
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include <math.h>

struct Key { unsigned a,b,c;
 __forceinline Key& operator=(const Key& k) { a=k.a; b=k.b; c=k.c; return *this; }
};
__forceinline unsigned GetHash(const Key& k) { return (k.a >> 6) ^ k.c ^ k.a; }
struct Pair { Key* key; unsigned* value; };
struct Entry { unsigned next; Key key; unsigned value; };
struct Table { unsigned count, mask; Entry entries[1]; };
struct Holder {
 Table* table;
 void FUN_00979750(unsigned);
 void FUN_0097A6E0(Pair*, volatile unsigned);
};
// Inserts a key and value into the hash table, relocating a collision if needed.

extern char DAT_00C19848;
struct KeyVtable { void* unk0; void (__fastcall *unk4)(GFxImageFileInfoKeyData*, int); };
// Creates resource data for image file information.

class GFxCharacter {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual unsigned char* vf40();
    unsigned char FUN_0097B1E0();
};

// Returns the byte at offset 0xe4 of the object obtained through virtual slot 0x40.

struct ScaleformObject {
    char pad0[0x60]; float unk60; float unk64; char pad68[2]; unsigned char flags6A;
    int FUN_0097B2A0(float x, float y);
};

struct RefData;
void __fastcall FUN_0090FC30(RefData**);
int __cdecl FUN_0090B0D0(char*, size_t, const char*, ...);
class RCPtr {
public:
 void FUN_0090F970(const char*);
 void FUN_0090F6E0(const char*);
};
struct GInput {
 virtual void vf0();
 virtual void vf1();
 virtual int vf2();
};
// Sprite layout agrees with GFxSprite::OnButtonEvent (parent +0x24, level +0x1A8).
class GFxSprite {
public:
 virtual void vf0();
 virtual void vf1();
 virtual const char*** vf2();
 char pad04[0x20];
 GFxSprite* unk24;
 char pad28[0x44];
 GInput unk6C;
 char pad70[0x138];
 int unk1A8;
 void FUN_0097B3D0(RCPtr*);
};
// Builds a character path or a level name in the supplied string.

typedef struct {
    virtual void f0();
    virtual void f1();
    virtual int f2();
} Interface;

void* __fastcall FUN_0099AD70(Interface* object);
void __fastcall FUN_00983360(void* object);

// Sets the record at param_1+4 to the enclosing object's +0x18 value minus 0x4000 and its tag byte to 4; calls 0x983360 first when the tag is 5 or more.

class GFxASCharacter {
public:    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual GFxASCharacter* vf21();    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual bool FUN_0097B640();
    int pad04[34];
    unsigned short unk8C;
};

// Resolves the character's state locally or through its associated character.

class GFxGenericCharacter {
public:
    char pad0[0x6c];
    void* unk6C;
    void FUN_0097B680(int, unsigned char);
};
// Forwards the arguments and this character to the object at offset 0x6c.

struct RefObj { int unk0[3]; int unkC; unsigned unk10; void FUN_009802B0(); };
struct Handle { RefObj* value; Handle(const Handle&); };
struct Wrapper { RefObj* object; Handle FUN_00980B30(); };
struct ScaleformStringRef { RefObj* node; unsigned GetLengthCached(); };
struct Object { int FUN_0097FD20(int); };
struct RefCounted;
struct RefHolder { void Assign(RefCounted**); };
__forceinline void Release(RefObj* p) { if (--p->unkC == 0) p->FUN_009802B0(); }
// Tests a string flag or its underscore-prefixed handle flag.

// From src/ThirdParty_Scaleform/0x0097A6E0_FUN_0097A6E0.cpp
// FUNCTION: 0x0097A6E0
void Holder::FUN_0097A6E0(Pair* pair, volatile unsigned hash) {
 if (!table) FUN_00979750(8);
 else if (table->count * 5 > table->mask * 4 + 4) FUN_00979750(table->mask * 2 + 2);
 Table* current = table;
 unsigned index = hash;
 index &= current->mask;
 ++current->count;
 Table* t = table;
 Entry* e = &t->entries[index];
 if (e->next == 0xfffffffe) {
  Key key = *pair->key;
  unsigned value = *pair->value;
  *(volatile unsigned*)&e->next = 0xffffffff;
  *(volatile unsigned*)&e->key.a = key.a;
  *(volatile unsigned*)&e->key.b = key.b;
  e->key.c = key.c;
  e->value = value;
  return;
 }
 unsigned freeIndex = index;
 do { freeIndex = (freeIndex + 1) & t->mask; } while (t->entries[freeIndex].next != 0xfffffffe);
 Entry* freeEntry = &t->entries[freeIndex];
 unsigned h = GetHash(e->key) & t->mask;
 if (h == index) {
  if (freeEntry != 0) { freeEntry->next=e->next; freeEntry->key=e->key; freeEntry->value=e->value; }
  e->key = *pair->key;
  e->value = *pair->value;
  *(volatile unsigned*)&e->next = freeIndex;
 } else {
  h = GetHash(e->key) & t->mask;
  Entry* prev = &t->entries[h];
  while (prev->next != index) prev = &t->entries[prev->next];
  if (freeEntry) *freeEntry = *e;
  prev->next = freeIndex;
  e->key = *pair->key;
  e->value = *pair->value;
  *(volatile unsigned*)&e->next = 0xffffffff;
 }
}

// From src/ThirdParty_Scaleform/0x0097AEE0_FUN_0097AEE0.cpp
// FUNCTION: 0x0097AEE0
GFxResourceData* FUN_0097AEE0(GFxResourceData* out, int a, int b, int c) {
    GFxImageFileInfoKeyData* mem = (GFxImageFileInfoKeyData*)GMemory::Alloc(0x1c);
    GFxImageFileInfoKeyData* p;
    if (mem) {
        GRefCountBaseImpl::InitNewRefCountMem(mem);
        p = ::new(mem) GFxImageFileInfoKeyData((Ref*)a,(Ref*)b,(Ref*)c);
    } else p = 0;
    GFxResourceData::DataInterface* iface = (GFxResourceData::DataInterface*)&DAT_00C19848;
    out->GFxResourceData::GFxResourceData(iface, p);
    if (p) p->Release();
    return out;
}

// From src/ThirdParty_Scaleform/0x0097B1E0_FUN_0097B1E0.cpp
// FUNCTION: 0x0097B1E0
unsigned char GFxCharacter::FUN_0097B1E0() {
    return vf40()[0xe4];
}

// From src/ThirdParty_Scaleform/0x0097B2A0_FUN_0097B2A0.cpp
// FUNCTION: 0x0097B2A0
int ScaleformObject::FUN_0097B2A0(float x, float y) {
    if ((flags6A & 0x0c) != 0 && x == unk60 && y == unk64) return 1;
    return 0;
}

// From src/ThirdParty_Scaleform/0x0097B3D0_FUN_0097B3D0.cpp
// FUNCTION: 0x0097B3D0
void GFxSprite::FUN_0097B3D0(RCPtr* out) {
 if (unk24) {
  unk24->FUN_0097B3D0(out);
  out->FUN_0090F970(".");
  out->FUN_0090F970(**vf2());
 } else if (unk6C.vf2() == 2) {
  char buf[64] = {0};
  FUN_0090B0D0(buf, 64, "_level%d", unk1A8);
  out->FUN_0090F6E0(buf);
 } else {
  FUN_0090FC30((RefData**)out);
 }
}

// From src/ThirdParty_Scaleform/0x0097B4A0_FUN_0097B4A0.cpp
// FUNCTION: 0x0097B4A0
void FUN_0097B4A0(char* param_1)
{
    unsigned char* pbVar1;
    char* iVar2;
    int edi;

    iVar2 = (char*)FUN_0099AD70(*(Interface**)(param_1 + 8));
    if (iVar2 == 0) {
        iVar2 = *(char**)(*(char**)(param_1 + 0x18) + 0x74);
    }
    pbVar1 = *(unsigned char**)(param_1 + 4);
    edi = *(int*)(iVar2 + 0x18);
    if (*pbVar1 >= 5) {
        FUN_00983360(pbVar1);
    }
    *(int*)(pbVar1 + 4) = edi - 0x4000;
    *pbVar1 = 4;
}

// From src/ThirdParty_Scaleform/0x0097B4E0_FUN_0097B4E0.cpp
// FUNCTION: 0x0097B4E0
void FUN_0097B4E0(float* m, float x, float y, float angle)
{
    float c = (float)cos(angle);
    float s = (float)sin(angle);
    float a = m[0], b = m[1], d = m[3], e = m[4];
    m[0] = x * (c * a - s * d);
    m[1] = y * (c * b - s * e);
    m[3] = x * (s * a + c * d);
    m[4] = y * (s * b + c * e);
}

// From src/ThirdParty_Scaleform/0x0097B640_FUN_0097B640.cpp
// FUNCTION: 0x0097B640
bool GFxASCharacter::FUN_0097B640()
{
    unsigned short flags = unk8C & 0x180;
    if (unk8C & 0x180)
        return flags == 0x180;
    GFxASCharacter* character = vf21();
    if (character != this)
        return character->FUN_0097B640();
    return true;
}

// From src/ThirdParty_Scaleform/0x0097B680_FUN_0097B680.cpp
// FUNCTION: 0x0097B680
void GFxGenericCharacter::FUN_0097B680(int a, unsigned char b) {
    typedef void (__thiscall *Fn)(void*, int, int, GFxGenericCharacter*);
    void* p = unk6C;
    (*(Fn***) &p)[0][4](p, a, b & 0xffffff01, this);
}

// From src/ThirdParty_Scaleform/0x0097B6A0_FUN_0097B6A0.cpp
// FUNCTION: 0x0097B6A0
unsigned FUN_0097B6A0(unsigned value)
{
    unsigned x = ((value >> 1) & 0x55555555) + (value & 0x55555555);
    x = ((x >> 2) & 0x33333333) + (x & 0x33333333);
    x = ((x >> 4) & 0x0f0f0f0f) + (x & 0x0f0f0f0f);
    return x % 255;
}

// From src/ThirdParty_Scaleform/0x0097BA20_FUN_0097BA20.cpp
// FUNCTION: 0x0097BA20
bool FUN_0097BA20(ScaleformStringRef* str, RefHolder* out) {
    if ((unsigned char)(str->node->unk10 >> 29) & 1) return true;
    if (str->GetLengthCached() > 0 && ((Object*)str)->FUN_0097FD20(0) == 95) {
        Handle h = ((Wrapper*)str)->FUN_00980B30();

        if ((unsigned char)(h.value->unk10 >> 28) & 1) {
            if (out) out->Assign((RefCounted**)&h.value);

            Release(h.value);
            return true;
        }
        Release(h.value);
    }
    return false;
}
