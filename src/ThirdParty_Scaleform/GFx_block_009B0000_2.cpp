#include <intrin.h>
#include <stddef.h>

#pragma intrinsic(_ReadWriteBarrier)
typedef unsigned int uint;
struct Word { uint value; };
struct Color { uint value; };
struct FUN_00922FC0_Object { Word* FUN_00922FC0(Word*); Color* FUN_00923000(Color*); };
struct Stub9DBE60 { bool Check() const; };
void __fastcall FUN_00924950(int*);
struct Entry { unsigned short a,b,c; unsigned short x:3, bit3:1, x2:6, bit10:1, bit11:1, bit12:1, bit13:1, bit14:1, bit15:1; };
struct Ref { int count; };
struct Obj;
struct ObjVTable { void (__fastcall *add)(Obj*); void (__fastcall *release)(Obj*, int); };
struct Obj { int a,b; ObjVTable* vt; };
struct State { Entry* begin; Entry* end; uint* cursor; Stub9DBE60 check; char pad[0x30-0x0d]; FUN_00922FC0_Object opts; char pad2[11]; unsigned char flags; char pad3[3]; uint current, base, color; int* ref; Obj* obj; uint mode; };
// Updates the current state from the next entry and its optional values.

class GASNumberObject {
public:
    int pad0[12];
    double value;
    void vfunction3(unsigned char* __restrict out);
};

struct RCPtr { char* ptr; void FUN_0090F6E0(const char*); };
int __cdecl FUN_0090B0D0(char*, size_t, const char*, ...);
char* __cdecl FUN_009B2B50(int, RCPtr*, int);
__forceinline bool IsNan(double value) { union { double d; unsigned __int64 q; } u; u.d=value; return (u.q & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL && (u.q & 0xfffffffffffffULL) != 0; }
__forceinline bool IsPosInf(double value) { union { double d; unsigned __int64 q; } u; u.d=value; return u.q == 0x7ff0000000000000ULL; }
__forceinline bool IsNegInf(double value) { union { double d; unsigned __int64 q; } u; u.d=value; return u.q == 0xfff0000000000000ULL; }
// Formats a number into a reference-counted string for the requested radix.

namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }
struct Log;
struct RefThing;
struct RefVtable { void (__thiscall *addref)(RefThing*); void (__fastcall *release)(RefThing*, int); };
struct RefThing { int unk0, unk4; RefVtable* unk8; int* FUN_00419080(); };
struct Value { unsigned char type; unsigned char pad1, pad2, pad3; int unk4, unk8, index; RefThing* FUN_00983120(Log*); void FUN_00983360(); };
struct ArrayEntry { int* ref; RefThing* object; __forceinline void Assign(RefThing* obj) {
        object = obj;
        if (obj) {
            int* newRef = obj->FUN_00419080();
            int* old = ref; if (old && --*old == 0) GMemory::Free(old);
            ref = newRef;

        } else {
            int* old = ref; if (old && --*old == 0) GMemory::Free(old);
            ref = 0;
        }
} };
struct ArrayData { ArrayEntry* entries; int unk4, unk8; void FUN_00924580(unsigned); };
struct Interface { virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c(); virtual void f30(); virtual bool f34(void*, void*, Value*); };
struct Argument { char* unk0; };
class GASNumberObject; class GASEnvironment; template<class T, class E> struct GASPrototype { char pad[0x48]; ArrayData* unk48; void FUN_009B3680(Argument*, unsigned, Interface*); };
// Initializes the array or resolves and stores a referenced object.

// best attempt, score 4 (0 = match), GPT-6 Luna (Codex): 0 bytes differ; helper call at 0x009B39E0 is an ecx/stack-argument member call, but checker rejects the truthful stand-in member name FUN_009B39E0 as differing from the address library's empty name. Free-function __thiscall is rejected by MSVC (C3865). Candidate matched bytes before trying alternate declaration.
struct ScaleformObject {
    int pad[8];
    void Initialize(unsigned value);
};
unsigned __int64 FUN_0041A9D0();

struct FUN_009B3C50Class {
    int pad[0x65c / 4];
    unsigned char flags[0x1d];
    bool FUN_009B3C50(unsigned index);
};

// Tests a bit in the flag array at offset 0x65c.

// Sets a flag for an index and forwards its associated values.
struct FUN_009B3D10_object {
    void FUN_009B3D10(int index, int value, int extra);
    void FUN_009B3B70(int index, int value, int zero, int five, int extra);
};

__forceinline void SetFlag(unsigned char* flags, int byteIndex, int index) {
    flags[byteIndex + 0x65c] |= (unsigned char)(1 << (index - (byteIndex << 3)));
}

struct Object { int pad[3]; };
void __fastcall FUN_009B3B40(void* object);
// Clears 100 bytes at 16-byte intervals from the embedded buffer.

// From src/ThirdParty_Scaleform/0x009B0550_FUN_009B0550.cpp
// FUNCTION: 0x009B0550
void __fastcall FUN_009B0550(State* s) {
 if (s->obj) s->obj->vt->release(s->obj,0);
 s->obj=0;
 _ReadWriteBarrier();
 if (s->begin && s->begin < s->end) {
  if (((unsigned char)((s->begin->bit14 != 0) << 7))) {
   if (((unsigned char)((s->begin->bit13 != 0) << 7))) {
    int* p=(int*)*s->cursor;
    if(p) ++*p;
    if(s->ref) FUN_00924950(s->ref);
    s->ref=p; _ReadWriteBarrier(); ++s->cursor;
   }
   if (((unsigned char)((s->begin->bit12 != 0) << 7))) { uint v=*s->cursor; s->current=v; s->base=v; s->cursor++; }
   if (((unsigned char)((s->begin->bit11 != 0) << 7))) {
    Obj* p=(Obj*)*s->cursor;
    if(p) p->vt->add(p);
    if(s->obj) s->obj->vt->release(s->obj,0);
    s->obj=p; _ReadWriteBarrier(); ++s->cursor;
   }
  }
  if (((unsigned char)((s->begin->bit10 != 0) << 7))) { s->mode=1; s->color=s->current; } else s->mode=0;
  if (!s->check.Check()) {
   s->current=s->base;
   if (!((s->begin->c & 0xf000u) > 0u) && !(((unsigned char)((s->begin->bit3 != 0) << 7)))) return;
   union { Word w; Color c; } tmp;
   if(s->flags & 0x10) s->current=s->opts.FUN_00922FC0(&tmp.w)->value;
   if(s->flags & 7) s->mode=s->flags & 7;
   _ReadWriteBarrier();
   if(s->flags & 0x20) { s->color=s->opts.FUN_00923000(&tmp.c)->value; return; }
   s->color=s->current;
  } else {
   if (((unsigned char)((s->begin->bit10 != 0) << 7))) {
    s->mode=1;
    s->color=s->current;
   }
  }
 }
}

// From src/ThirdParty_Scaleform/0x009B2C80_FUN_009B2C80.cpp
// FUNCTION: 0x009B2C80
void GASNumberObject::vfunction3(unsigned char* __restrict out) {
    *(double*)(out + 4) = value;
    *out = 3;
}

// From src/ThirdParty_Scaleform/0x009B2E20_FUN_009B2E20.cpp
// FUNCTION: 0x009B2E20
char* FUN_009B2E20(double value, RCPtr* result, int radix) {
 char fmt[20]; char buf[129];
 const char* format;
 if (radix > 0) format = "%.14g";
 else { FUN_0090B0D0(fmt, 20, "%%.%dg", radix >= -14 ? -radix : 14); format = fmt; radix = 10; }
 if (IsNan(value)) result->FUN_0090F6E0("NaN");
 else if (IsPosInf(value)) result->FUN_0090F6E0("Infinity");
 else if (IsNegInf(value)) result->FUN_0090F6E0("-Infinity");
 else {
  switch(radix) {
   case 10: FUN_0090B0D0(buf, 129, format, value); break;
   case 2: case 8: case 16: return FUN_009B2B50((int)value, result, radix);
  }
  result->FUN_0090F6E0(buf);
 }
 return result->ptr + 12;
}

// From src/ThirdParty_Scaleform/0x009B3680_FUN_009B3680.cpp
// FUNCTION: 0x009B3680
void GASPrototype<GASNumberObject, GASEnvironment>::FUN_009B3680(Argument* arg, unsigned count, Interface* iface) {
    if (!(unk48 || iface)) {
        ArrayData* p = (ArrayData*)GMemory::Alloc(12);
        if (p) { p->entries = 0; p->unk4 = 0; p->unk8 = 0; p->FUN_00924580(count); } else p = 0;
        unk48 = p;
        return;
    }
    Value v; v.type = 0; Argument* a = arg; char* name = a->unk0 + 0x11c;
    if (((Interface*)((char*)iface + 0x10))->f34(a, name, &v)) {
        RefThing* obj = v.FUN_00983120(0);
        if (obj) obj->unk8->addref(obj);
        ArrayEntry* entry = &unk48->entries[count];
        entry->Assign(obj);
        if (obj) obj->unk8->release(obj, 0);
    }
    if (v.type >= 5) v.FUN_00983360();
}

// From src/ThirdParty_Scaleform/0x009B3B10_FUN_009B3B10.cpp
// FUNCTION: 0x009B3B10
struct FUN_009B3B10 {
    int pad[8];
    void Initialize(unsigned value);
    FUN_009B3B10();
};
FUN_009B3B10::FUN_009B3B10() {
    pad[8] = 0x587c4;
    pad[9] = 7;
    Initialize((unsigned)FUN_0041A9D0());
}

// From src/ThirdParty_Scaleform/0x009B3C50_FUN_009B3C50.cpp
// FUNCTION: 0x009B3C50
bool FUN_009B3C50Class::FUN_009B3C50(unsigned index)
{
    if (index <= 0xe4) {
    int byteIndex = (int)index >> 3;
    unsigned char mask = 1 << (index - byteIndex * 8);
    if (flags[byteIndex] & mask) return true;
    return false;
    }
    return false;
}

// From src/ThirdParty_Scaleform/0x009B3D10_FUN_009B3D10.cpp
// FUNCTION: 0x009B3D10
void FUN_009B3D10_object::FUN_009B3D10(int index, int value, int extra) {
    if ((unsigned)index <= 0xe4) {
        SetFlag((unsigned char*)this, index >> 3, index);
        ((FUN_009B3D10_object*)((char*)this + 0x10))->FUN_009B3B70(index, value, 0, 5, extra);
    }
}

// From src/ThirdParty_Scaleform/0x009B3DB0_FUN_009B3DB0.cpp
// FUNCTION: 0x009B3DB0
Object* __fastcall FUN_009B3DB0(Object* object) {
    int count = 99;
    unsigned char* p = (unsigned char*)object + 0x0d;
    do {
        *p = 0;
        p += 0x10;
        --count;
    } while (count >= 0);
    FUN_009B3B40(object);
    return object;
}
