#include <string.h>
#include <intrin.h>

typedef struct {
 int FUN_0099FE80(const char*, int, int*);
 int FUN_009A00F0(const char*, int, char, int*);
} Unknown;
// Searches comma-separated entries until one succeeds.

struct FUN_0090F390_Object {
    void FUN_0090F390(int);
    void FUN_0090F610(const char*, unsigned);
    int pad[5];
    unsigned short unk14;
    unsigned short unk16;
};
struct FUN_009A01D0_Object {
    int pad[5];
    FUN_0090F390_Object unk14;
    void FUN_009A01D0(const char*, unsigned);
};
// Replaces the string contents and sets its flag.

// Stand-in layout: this+0x14 is a sub-object whose methods 0x90F390 and 0x90F560 are called on it;
// this+0x2a is a flags word that gets bit 0x100 set.

int FUN_0091F8A0(unsigned short* p);

class Sub14 {
public:
    void FUN_0090F390(int flag);
    void FUN_0090F560(unsigned short* p, int n);
};

class Obj {
public:
    char pad0[0x14];
    Sub14 sub14;
    char pad1[0x2a - 0x15];
    unsigned short flags;
    void FUN_009A0220(unsigned short* p, int n);
};

struct FUN_0090F830_this {
    void FUN_0090F830(int* value);
};
struct GFxTextFormat {
    char pad14[0x14];
    FUN_0090F830_this inner;
    char pad28[0x16];
    void FUN_009A0260(int* value);
};

// Sets the embedded object's value, then marks the format flag at +0x2a.

struct FUN_009A0280_Class {
    int pad0[10];
    unsigned char unk28;
    unsigned char unk29;
    unsigned short unk2A;
    void FUN_009A0280(unsigned char value);
};

struct FUN_009A02A0_Class {
    int pad0[10];
    unsigned char unk28;
    unsigned char unk29;
    unsigned short unk2A;
    void FUN_009A02A0(unsigned char value);
};

struct UnnamedScaleformObject {
    char pad0[0x10];
    unsigned* unk10;

    unsigned* FUN_009A02D0(unsigned* out);
};

// Copies the first word from the object at +0x10 when out is non-null, then returns +4.

struct FUN_009A0300_Owner {
    int pad0[4];
    unsigned* values;
    void Set(unsigned index, unsigned value);
};

// Stores a value in the indexed array at +0x10 when the index is in range.

class GMemory {
public:
	static void __stdcall Free(void* ptr);
};

struct Holder {
	char pad0[0x10];
	void* ptr;
	void Release();
};

unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
struct HashData { unsigned a, b, c, d; };
__forceinline unsigned Hash(const unsigned char* data, unsigned i) { unsigned hash = 0x1505; do { --i; hash = hash * 0x1003f + data[i]; } while (i > 0); return hash; }
struct StringView { unsigned length; const unsigned char* text; };
__forceinline StringView View(const unsigned* p) { StringView v; v.length = *p & 0x7fffffff; v.text = (const unsigned char*)(p+3); return v; }
// Hashes a 16-byte value and two strings.

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct Data {
    char pad0[0x10];
    unsigned* unk10;
    unsigned short unk14;
    short unk16, unk18;
    unsigned short unk1A, unk1C;
    char pad1E[2];
    unsigned unk20, unk24;
    unsigned char unk28;
    char pad29;
    unsigned short flags;
};
// Hashes the fields selected by the flags.

// From src/ThirdParty_Scaleform/0x009A00F0_FUN_009A00F0.cpp
// FUNCTION: 0x009A00F0
int Unknown::FUN_009A00F0(const char* __restrict text, int arg, char split, int* __restrict out) {
 char buffer[128];
 if (!split) return FUN_0099FE80(text, arg, out);

 int result = 0;
 const char* comma;
 do {
  comma = strchr(text, ',');
  const char* part;
  if (comma) {
   unsigned length = comma - text;
   if (length > 127) continue;
   strncpy_s(buffer, 127, text, length);
   buffer[length] = 0;
   part = buffer;
   text += length + 1;
  } else part = text;
  
  result = FUN_0099FE80(part, arg, out);
  if (result) break;
 } while (comma);
 return result;
}

// From src/ThirdParty_Scaleform/0x009A01D0_FUN_009A01D0.cpp
// FUNCTION: 0x009A01D0
void FUN_009A01D0_Object::FUN_009A01D0(const char* s, unsigned n) {
    if (n == (unsigned)-1) n = strlen(s);
    unk14.FUN_0090F390(0);
    unk14.FUN_0090F610(s, n);
    unk14.unk16 |= 0x100;
}

// From src/ThirdParty_Scaleform/0x009A0220_FUN_009A0220.cpp
// FUNCTION: 0x009A0220
void Obj::FUN_009A0220(unsigned short* p, int n)
{
    if (n == -1) {
        n = FUN_0091F8A0(p);
    }
    sub14.FUN_0090F390(0);
    sub14.FUN_0090F560(p, n);
    flags = flags | 0x100;
}

// From src/ThirdParty_Scaleform/0x009A0260_FUN_009A0260.cpp
// FUNCTION: 0x009A0260
void GFxTextFormat::FUN_009A0260(int* value) {
    inner.FUN_0090F830(value);
    *(unsigned short*)((char*)this + 0x2a) |= 0x100;
}

// From src/ThirdParty_Scaleform/0x009A0280_FUN_009A0280.cpp
// FUNCTION: 0x009A0280
void FUN_009A0280_Class::FUN_009A0280(unsigned char value) {
    if (value != 0) {
        unk28 |= 4;
    } else {
        unk28 &= 0xfb;
    }
    unk2A |= 0x40;
}

// From src/ThirdParty_Scaleform/0x009A02A0_FUN_009A02A0.cpp
// FUNCTION: 0x009A02A0
// Sets or clears the bit at +0x28 and always sets bit 0x80 at +0x2A.
void FUN_009A02A0_Class::FUN_009A02A0(unsigned char value) {
    if (value != 0) {
        unk28 |= 8;
    } else {
        unk28 &= 0xf7;
    }
    unk2A |= 0x80;
}

// From src/ThirdParty_Scaleform/0x009A02D0_FUN_009A02D0.cpp
// FUNCTION: 0x009A02D0
unsigned* UnnamedScaleformObject::FUN_009A02D0(unsigned* out) {
    if (unk10) {
        if (out) {
            *out = *unk10;
        }
        return unk10 + 1;
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x009A0300_FUN_009A0300.cpp
// FUNCTION: 0x009A0300
void FUN_009A0300_Owner::Set(unsigned index, unsigned value) {
    unsigned* values = this->values;
    if (values && index < values[0])
        values[index + 1] = value;
}

// From src/ThirdParty_Scaleform/0x009A0320_FUN_009A0320.cpp
// FUNCTION: 0x009A0320
void Holder::Release() {
	GMemory::Free(ptr);
	ptr = 0;
}

// From src/ThirdParty_Scaleform/0x009A0340_FUN_009A0340.cpp
// FUNCTION: 0x009A0340
bool __fastcall FUN_009A0340(void* self, void*, unsigned int* other) {
    unsigned int* p = *(unsigned int**)((char*)self + 0x10);
    if (p == other) return true;
    if (!p || !other || *p != *other) return false;
    return memcmp(p + 1, other + 1, *p * 4) == 0;
}

// From src/ThirdParty_Scaleform/0x009A0420_FUN_009A0420.cpp
// FUNCTION: 0x009A0420
unsigned __fastcall FUN_009A0420(unsigned char* p)
{
    HashData data;
    data.a = *(unsigned*)(p + 0x48);
    data.b = *(unsigned*)(p + 0x4c);
    data.c = *(unsigned*)(p + 0x50);
    data.d = p[0x54];
    unsigned hash = Hash((unsigned char*)&data, 16);
    unsigned* a = *(unsigned**)(p + 0x40);
    StringView av = View(a);
    unsigned h = FUN_0090F100(av.text, av.length, 0x1505) ^ hash;
    unsigned* b = *(unsigned**)(p + 0x44);
    StringView bv = View(b);
    return FUN_0090F100(bv.text, bv.length, 0x1505) ^ h;
}

// From src/ThirdParty_Scaleform/0x009A0770_FUN_009A0770.cpp
// FUNCTION: 0x009A0770
unsigned __stdcall FUN_009A0770(Data* x) {
 unsigned short flags=x->flags;
 unsigned hash=0;
 if (((unsigned char)(flags >> 6) & 1) && x->unk10) {
  _ReadWriteBarrier(); unsigned n=*x->unk10*4+4; unsigned *p=x->unk10;
  hash=0x1505;
  while(n>0) { unsigned c=((unsigned char*)p)[--n]; hash=hash*0x1003f+c; }
 }
 if ((unsigned char)(flags >> 1) & 1) hash ^= x->unk14;
 if ((unsigned char)(flags >> 2) & 1) hash ^= x->unk16 << 8;
 if ((unsigned char)(flags >> 3) & 1) hash ^= x->unk18 << 12;
 if ((unsigned char)(flags >> 4) & 1) hash ^= x->unk1A << 16;
 if ((unsigned char)(flags >> 5) & 1) hash ^= x->unk1C << 18;
 unsigned f=x->unk20; unsigned v=(unsigned)(((unsigned char)(flags >> 7) & 1) && x->unk28);
 return (((flags << 8) | f)*2 | (unsigned char)v) ^ (x->unk24 << 10) ^ hash;
}
