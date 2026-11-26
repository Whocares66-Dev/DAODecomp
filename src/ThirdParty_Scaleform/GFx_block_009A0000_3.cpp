#include "GRefCountBaseImpl.h"
#include <intrin.h>
#include <string.h>
#include "gfx/GMemory.h"

struct GString {
    int* p;
    GString() throw();
    ~GString() throw();
};

__forceinline const GString& Empty()
{
    static GString value;
    return value;
}

class GFxTextFormat {
public:
    char pad0[0x10];
    GString unk10;
    char pad14[0x16];
    unsigned short unk2A;
    const GString& FUN_009A0850() const;
};

// Returns the format's string at +0x10, or a shared empty string when absent.

class GFxTextParagraphFormat : public GRefCountBaseImpl {
public:
 unsigned int* unk10; unsigned short unk14; short unk16, unk18; unsigned short unk1A, unk1C; int unk20, unk24; unsigned char unk28; unsigned short flags;
 template<int N> __forceinline bool Has() const { return (flags >> N) & 1 ? true : false; }
 __forceinline bool Get28() const { union { unsigned normalized; bool value; } v; if (unk28) v.normalized = 1; else v.normalized = 0; return v.value; }
 __forceinline void Set28(bool v) { flags |= 0x80; unk28 = v; }
 __forceinline void Set14(unsigned v) { flags |= 2; unk14 = (unsigned short)v; }
 __forceinline void Set16(int v) { flags |= 4; unk16 = (short)v; }
 __forceinline void Set18(int v) { flags |= 8; unk18 = (short)v; }
 __forceinline void Set1A(unsigned v) { flags |= 16; unk1A = (unsigned short)v; }
 __forceinline void Set1C(unsigned v) { flags |= 32; unk1C = (unsigned short)v; }
 __forceinline int Get20() const { return unk20; }
 __forceinline int Get24() const { return unk24; }
 __forceinline void Set20(int v) { unk20 = v; flags |= 1; }
 __forceinline void Set24(int v) { flags |= 0x100; unk24 = v; }
 GFxTextParagraphFormat() : unk10(0), unk14(0), unk16(0), unk18(0), unk1A(0), unk1C(0), unk20(0), unk24(0), unk28(0), flags(0) {}
 bool FUN_009A0340(unsigned int*);
 void FUN_009A0890(unsigned int*);
 GFxTextParagraphFormat FUN_009A09B0(const GFxTextParagraphFormat& other) throw();
};
// Intersects the formatting attributes shared by two paragraph formats.

struct StringData { char pad[12]; char text[1]; };
struct StringRef {
    StringData* data;
    unsigned FUN_0090EEA0();
    void FUN_0090F390(int);
    void FUN_0090F610(const char*, unsigned);
};
int __stdcall FUN_0090F020(const char*, const char*, int);
void __fastcall FUN_00924950(int*);
struct ScaleformObject {
    char pad[0x10];
    StringRef str;
    char pad14[8];
    int* unk1C;
    char pad20[10];
    struct { unsigned short low:11; unsigned short active:1; unsigned short high:4; } unk2A;
    void FUN_009A0C20(const char*, unsigned);
};
// Updates the string and its associated flags.

struct Obj {
    int unk00[7]; Obj* unk1C; unsigned char unk20[10]; unsigned short unk2A;
    void FUN_00924950();
    void FUN_009A0E80(unsigned char enabled);
};
// Updates a flag and clears the cached object when its value changes.

struct Key { int refs; char flag; };
struct Item;
struct Ops { void (__fastcall *a)(Item*); void (__fastcall *b)(Item*, int); };
struct Sub;
struct SubOps { void* pad[20]; bool (__thiscall *f)(Sub*, void*, void*, int); };
struct Sub { SubOps* ops; };
struct Item { int pad[2]; Ops* ops; int unkC; Sub sub; };
struct Entry { Key* key; Item* value; };
struct Array { Entry* entries; unsigned size; };
struct GASTextFormatObject; struct GASEnvironment;
template<class T, class U> class GASPrototype { public: char pad[0xa0]; Array* array; bool FUN_009A3C80(void*, GASPrototype*); };
// Searches prototype entries for a matching value.

// From src/ThirdParty_Scaleform/0x009A0850_FUN_009A0850.cpp
// FUNCTION: 0x009A0850
const GString& GFxTextFormat::FUN_009A0850() const
{
    const GString& empty = Empty();
    if ((unsigned char)(unk2A >> 2) & 1)
        return unk10;
    return empty;
}

// From src/ThirdParty_Scaleform/0x009A09B0_FUN_009A09B0.cpp
// FUNCTION: 0x009A09B0
GFxTextParagraphFormat GFxTextParagraphFormat::FUN_009A09B0(const GFxTextParagraphFormat& other) throw() {
 GFxTextParagraphFormat result;
 if (Has<0>() && other.Has<0>() && Get20() == other.Get20()) { result.Set20(other.Get20()); }
 if (Has<7>() && other.Has<7>() && Get28() == other.Get28()) { result.Set28(other.Get28()); }
 if (Has<1>() && other.Has<1>() && unk14 == other.unk14) { result.Set14(other.unk14); }
 if (Has<2>() && other.Has<2>() && unk16 == other.unk16) { result.Set16(other.unk16); }
 if (Has<3>() && other.Has<3>() && unk18 == other.unk18) { result.Set18(other.unk18); }
 if (Has<4>() && other.Has<4>() && unk1A == other.unk1A) { result.Set1A(other.unk1A); }
 if (Has<5>() && other.Has<5>() && unk1C == other.unk1C) { result.Set1C(other.unk1C); }
 if (Has<6>() && other.Has<6>() ) { unsigned* value = other.unk10; if (FUN_009A0340(value)) result.FUN_009A0890(value); }
 if (Has<8>() && other.Has<8>() && Get24() == other.Get24()) { result.Set24(other.Get24()); }
 return result;
}

// From src/ThirdParty_Scaleform/0x009A0C20_FUN_009A0C20.cpp
// FUNCTION: 0x009A0C20
void ScaleformObject::FUN_009A0C20(const char* text, unsigned len) {
    if (len == -1) len = strlen(text);
    if ((unsigned char)(*(unsigned short*)&unk2A >> 11) & 1) {
        const char* current;
        if (str.FUN_0090EEA0() == len) {
            current = str.data->text;
            if (FUN_0090F020(current, text, len) == 0) goto update;
        }
        {
            if (unk1C) FUN_00924950(unk1C);
            unk1C = 0;
            _ReadWriteBarrier();
            unk2A.active = 0;
        }
    }
update:
    str.FUN_0090F390(0);
    str.FUN_0090F610(text, len);
    unk2A.low |= 4;
    if (!strchr(str.data->text, ',')) unk2A.high |= 1;
    else unk2A.high &= ~1;
}

// From src/ThirdParty_Scaleform/0x009A0E80_FUN_009A0E80.cpp
// FUNCTION: 0x009A0E80
void Obj::FUN_009A0E80(unsigned char enabled)
{
    unsigned char shiftedFlag = (unsigned char)(unk2A >> 11);
    if ((shiftedFlag & 1) != 0) {
        if (((unk20[8] >> 1) & 1) != enabled) {
            if (unk1C != 0) unk1C->FUN_00924950();
            unk1C = 0; _ReadWriteBarrier();
            unk2A &= 0xF7FF;
        }
    }
    if (enabled) { unk20[8] |= 2; unk2A |= 0x20; return; }
    unk20[8] &= 0xFD;
    unk2A |= 0x20;
}

// From src/ThirdParty_Scaleform/0x009A3C80_FUN_009A3C80.cpp
// FUNCTION: 0x009A3C80
template<class T, class U> bool GASPrototype<T,U>::FUN_009A3C80(void* a, GASPrototype* b) {
 if (this == b) return true;
 if (array) {
  unsigned count = array->size;
  for (unsigned i=0; i<count; ++i) {
   Entry* e = &array->entries[i];
   if (e->value && !e->key->flag) {
    Key* k = e->key; if (k && --k->refs == 0) GMemory::Free(k);
    e->key = 0; e->value = 0;
   }
   Item* p = e->value;
   if (p) {
    p->ops->a(p); p->ops->a(p); p->ops->b(p,0);
    bool result = p->sub.ops->f(&p->sub,a,b,1);
    if (result) { p->ops->b(p,0); return true; }
    p->ops->b(p,0);
   }
  }
 }
 return false;
}
template class GASPrototype<GASTextFormatObject,GASEnvironment>;
