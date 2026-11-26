#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include <intrin.h>
#include <string.h>

int __stdcall FUN_0090F000(const char* left, const char* right);

struct GStringData {
    int unk0;
    int unk4;
    long refs;
    char text[1];
};

struct GString {
    GStringData* data;
};

__forceinline int compareNames(const GString& left, GStringData* right)
{
    return FUN_0090F000(left.data->text, right->text);
}



struct GFxTextFormat : GRefCountBaseImpl {
    GString unk10;
    GString unk14;
    int unk18;
    int unk1C;
    unsigned unk20;
    unsigned short unk24;
    unsigned short unk26;
    unsigned char flag0 : 1;
    unsigned char flag1 : 1;
    unsigned short unk2A;

    __forceinline bool hasName() const { return (unsigned char)(unk2A >> 2) & 1; }
    __forceinline bool hasHandle() const { return (unsigned short)(unk2A >> 11) & 1; }
    int FUN_009A04B0(const GFxTextFormat& other) const;
};

// Compares the names case-insensitively or matches the handles, then compares both format flags.

struct StringView { unsigned length; const unsigned char* text; };
__forceinline StringView View(const unsigned* p) { StringView v; v.length = *p & 0x7fffffff; v.text = (const unsigned char*)(p+3); return v; }
__forceinline unsigned Hash(const unsigned char* data, unsigned i) { unsigned hash = 0x1505; do { --i; hash = hash * 0x1003f + data[i]; } while (i > 0); return hash; }
struct StringRef { unsigned* p; int FUN_0090EEA0(); };
struct Value { char pad[16]; unsigned* p10; StringRef p14; unsigned char* p18; void* p1c; unsigned p20; short p24; unsigned short p26; unsigned char p28; char pad29; union { unsigned short flags; struct { unsigned short f0:1, f1:1, f2:1, f3:1, f4:4, f8:1, f9:1, f10:1, rest:5; }; }; };
unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
unsigned __fastcall FUN_009A0420(unsigned char*);
// Hashes the value's packed fields and optional strings.

struct GFxTextParagraphFormat {
 char pad[0x10];
 unsigned* unk10;
 unsigned short unk14;
 short unk16, unk18;
 unsigned short unk1A, unk1C;
 char pad1E[2];
 int unk20, unk24;
 unsigned char unk28, pad29;
 union { struct { unsigned short flag0:1, flag1:1, flag2:1, flag3:1, flag4:1, flag5:1, flag6:1, flag7:1, flag8:1; }; unsigned short flagBits; };
 template<int N> __forceinline bool Get() const { bool v = (flagBits >> N) & 1;  return v; }
 GFxTextParagraphFormat(const GFxTextParagraphFormat&);
 void FUN_009A0890(unsigned*);
 GFxTextParagraphFormat* FUN_009A08C0(GFxTextParagraphFormat*, const GFxTextParagraphFormat*);
};
// Copies a format and applies fields present in a second format.

struct RCPtr {
    char* p;
    int FUN_0090EEA0();
    void Assign(const RCPtr& other);
};
int __stdcall FUN_0090F000(char*, char*);
void __fastcall FUN_00924950(int*);
__forceinline int compareStrings(char* a, char* b) { char* y = b + 12; char* x = a + 12; return FUN_0090F000(x,y); }
struct GFxUnknown {
    char pad0[0x10];
    RCPtr unk10;
    char pad14[8];
    int* unk1C;
    char pad20[10];
    unsigned short unk2A;
    void FUN_009A0B80(const RCPtr&);
};
// Updates the stored string and its associated flags.

struct Owner {
    void FUN_009A0C20(const char* text, unsigned length);
    void FUN_009A0DC0(const char* text, unsigned length);
};
// Computes an omitted length and forwards the text and length.

struct Obj {
    int pad0[7]; Obj* unk1C; unsigned char unk20[8]; unsigned char flags28; unsigned char unk29; unsigned short flags2A;
    void FUN_00924950();
    void FUN_009A0E20(unsigned char value);
};
// Updates a flag and clears the cached object when its value changes.

struct Fields;
struct Sub { void FUN_0090F390(int); };
struct Fields {
 char pad0[0x14]; Sub sub; char pad18[8]; unsigned int unk20; unsigned short unk24; char pad26[4]; unsigned short unk2A;
 void FUN_009A0C20(const char*, int);
 void FUN_00985A80(float);
 void FUN_009A0E20(unsigned char);
 void FUN_009A0E80(unsigned char);
 void FUN_009A0280(unsigned char);
 static void __stdcall FUN_009A02A0(unsigned char);
 void FUN_009A13C0();
};
// Initializes text formatting defaults.

struct Node { int pad0[3]; int count; };
struct Item { unsigned flags; int pad[2]; };
struct ItemRef { Item* item; };
struct Ref { Node* p; };
struct Table { Node* FUN_009803E0(void*, unsigned); };
struct Middle { int pad[0x8b]; Table table; __forceinline Node* Find(ItemRef* ref) { Item* item = ref->item; unsigned flags = item->flags & 0x7fffffff; return table.FUN_009803E0(item + 1, flags); } };
struct Object { int pad[4]; Middle middle; };
struct Receiver { Object* object; Ref* FUN_009A1440(Ref*, ItemRef*); };
// Finds an item and increments its reference count.

struct State;
void __fastcall FUN_00980BF0(State*);
struct GASValue {
    unsigned char type; unsigned char pad1; unsigned short pad2; int pad4, pad8, padC;
    GASValue* FUN_00983020(GASValue*, unsigned int);
    void FUN_00980E50(GASValue*);
    void FUN_00983360();
};
struct GASObject { void vfunction13(void*, void*, GASValue*, void*); };
union Arg { GASValue* value; unsigned char type; };
// Copies a value and invokes the object operation with a temporary value.

template<class T, class E> class GASPrototype { public: GASPrototype(int*, int, int); int pad[3]; };
class GASTextFormatObject { public: int pad[4]; };
class GASEnvironment;
extern int DAT_00B4FC20;
class GASTextFormatProto : public GASPrototype<GASTextFormatObject, GASEnvironment> {
public:
    static int vftable;
    static int vftable_at_10;
    GASTextFormatProto(int*, int, int);
    void FUN_009AC430(int*, int*, int);
};

// From src/ThirdParty_Scaleform/0x009A04B0_FUN_009A04B0.cpp
// FUNCTION: 0x009A04B0
int GFxTextFormat::FUN_009A04B0(const GFxTextFormat& other) const
{
    if (!hasName() || !other.hasName() || compareNames(unk10, other.unk10.data)) {
        if (!hasHandle() || !other.hasHandle() || unk1C != other.unk1C)
            return 0;
    }
    if (flag0 != other.flag0 || flag1 != other.flag1)
        return 0;
    return 1;
}

// From src/ThirdParty_Scaleform/0x009A0530_FUN_009A0530.cpp
// FUNCTION: 0x009A0530
unsigned __stdcall FUN_009A0530(Value* v) {
 unsigned data[4]; data[1]=0; data[0]=0;
 data[2]=0; data[3]=0;
 if ((*(unsigned char*)&v->flags & 1) || ((unsigned char)(unsigned short)(v->flags >> 10) & 1)) data[0]=v->p20;
 if (((unsigned char)(v->flags >> 1)) & 1) data[1]=v->p24;
 if (((unsigned char)(v->flags >> 3)) & 1) data[1] |= (unsigned)v->p26 << 16;
 data[0] |= (unsigned)v->p28 << 24;
 data[1] |= (unsigned)v->flags << 24;
 
 if (v->p1c) data[2]=1;
 if (((unsigned char)(v->flags >> 9) & 1) && v->p18) data[3]=FUN_009A0420(v->p18);
 unsigned hash=Hash((unsigned char*)data,16);
 if (((unsigned char)(v->flags >> 2)) & 1) { StringView view=View(v->p10); hash ^= FUN_0090F100(view.text,view.length,0x1505); }
 if ((v->flags & 0x100) && v->p14.FUN_0090EEA0()) { StringView view=View(v->p14.p); hash ^= FUN_0090F100(view.text,view.length,0x1505); }
 return hash;
}

// From src/ThirdParty_Scaleform/0x009A08C0_FUN_009A08C0.cpp
// FUNCTION: 0x009A08C0
GFxTextParagraphFormat* GFxTextParagraphFormat::FUN_009A08C0(GFxTextParagraphFormat* out, const GFxTextParagraphFormat* src) {
 out->GFxTextParagraphFormat::GFxTextParagraphFormat(*this);
 if (src->flag0) { int v = src->unk20; out->flag0 = 1; out->unk20 = v; }
 if (src->Get<7>()) { int v = src->unk28 != 0; out->flag7 = 1; out->unk28 = v; }
 if (src->Get<1>()) { unsigned short v = src->unk14; out->flag1 = 1; out->unk14 = v; }
 if (src->Get<2>()) { int v = src->unk16; _ReadWriteBarrier(); out->flag2 = 1; out->unk16 = v; }
 if (src->Get<3>()) { int v = src->unk18; _ReadWriteBarrier(); out->flag3 = 1; out->unk18 = v; }
 if (src->Get<4>()) { unsigned short v = src->unk1A; out->flag4 = 1; out->unk1A = v; }
 if (src->Get<5>()) { unsigned short v = src->unk1C; out->flag5 = 1; out->unk1C = v; }
 if (src->Get<6>()) { unsigned* v = src->unk10; _ReadWriteBarrier(); out->FUN_009A0890(v); }
 if (src->flag8) { int v = src->unk24; out->flag8 = 1; out->unk24 = v; }
 return out;
}

// From src/ThirdParty_Scaleform/0x009A0B80_FUN_009A0B80.cpp
// FUNCTION: 0x009A0B80
void GFxUnknown::FUN_009A0B80(const RCPtr& value) {
    if ((unsigned char)(unk2A >> 11) & 1) {
        if (unk10.FUN_0090EEA0() != const_cast<RCPtr&>(value).FUN_0090EEA0() ||
            compareStrings(unk10.p, value.p)) {
            if (unk1C) FUN_00924950(unk1C);
            unk1C = 0; _ReadWriteBarrier();
            unk2A &= 0xf7ff;
        }
    }
    unk10.Assign(value);
    unk2A |= 4;
    if (strchr(unk10.p + 12, ',' ) == 0) unk2A |= 0x1000;
    else unk2A &= 0xefff;
}

// From src/ThirdParty_Scaleform/0x009A0DC0_FUN_009A0DC0.cpp
// FUNCTION: 0x009A0DC0
void Owner::FUN_009A0DC0(const char* text, unsigned length) {
    if (length == 0xffffffffu) length = strlen(text);
    FUN_009A0C20(text, length);
}

// From src/ThirdParty_Scaleform/0x009A0E20_FUN_009A0E20.cpp
// FUNCTION: 0x009A0E20
void Obj::FUN_009A0E20(unsigned char value) {
    unsigned short f = flags2A >> 11;
    if ((unsigned char)f & 1) {
        if ((flags28 & 1) != value) {
            if (unk1C) unk1C->FUN_00924950();
            unk1C = 0; _ReadWriteBarrier();
            flags2A &= 0xf7ff;
        }
    }
    if (value) { flags28 |= 1; flags2A |= 0x10; }
    else { flags28 &= 0xfe; flags2A |= 0x10; }
}

// From src/ThirdParty_Scaleform/0x009A13C0_FUN_009A13C0.cpp
// FUNCTION: 0x009A13C0
void Fields::FUN_009A13C0() {
 unk20 &= 0xff000000;
 unk2A |= 1;
 FUN_009A0C20("Times New Roman", -1);
 FUN_00985A80(12.0f);
 FUN_009A0E20(0);
 FUN_009A0E80(0);
 FUN_009A0280(0);
 FUN_009A02A0(0);
 unk20 |= 0xff000000;
 unk2A &= 0xfbfd;
 unk24 = 0;
 sub.FUN_0090F390(0);
 unk2A &= 0xfeff;
}

// From src/ThirdParty_Scaleform/0x009A1440_FUN_009A1440.cpp
// FUNCTION: 0x009A1440
Ref* Receiver::FUN_009A1440(Ref* out, ItemRef* ref) {
    Node* n = object->middle.Find(ref);
    ++n->count;
    out->p = n;
    return out;
}

// From src/ThirdParty_Scaleform/0x009A1480_FUN_009A1480.cpp
// FUNCTION: 0x009A1480
bool __fastcall FUN_009200A0(char* self, void*, int** context, Arg arg)
{
    GASValue temp;
    ((GASValue*)(self + 0x88))->FUN_00980E50(arg.value->FUN_00983020(&temp, 0));
    FUN_00980BF0((State*)&temp);
    arg.type = 3;
    temp.type = 10;
    ((GASObject*)(self + 0x10))->vfunction13(context, (char*)*context + 0x124, &temp, &arg);
    if (temp.type >= 5) temp.FUN_00983360();
    return true;
}

// From src/ThirdParty_Scaleform/0x009A3F00_FUN_009A3F00.cpp
// FUNCTION: 0x009A3F00
GASTextFormatProto::GASTextFormatProto(int* a, int b, int c)
    : GASPrototype<GASTextFormatObject, GASEnvironment>(a, b, c) {
    *(int*)this = (int)&GASTextFormatProto::vftable;
    *(int*)((char*)this + 0x10) = (int)&GASTextFormatProto::vftable_at_10;
    FUN_009AC430(a, &DAT_00B4FC20, b);
}
