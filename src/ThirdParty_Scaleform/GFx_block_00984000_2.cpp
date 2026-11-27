#include "GASEnvironment.h"  // verified class header (tools/adopt.py)
#include <ctype.h>
#include <string.h>
#include <windows.h>
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)

extern "C" unsigned short __cdecl _towlower(int);
void FUN_00985200(int a, int b, int c, int d);

struct RefObj {
    int pad0[3];
    int refs;
    void FUN_009802B0();
};

#pragma pack(push, 4)
struct GASValue {
    unsigned char type;
    union {
        double number;
        RefObj* obj;
    };
    int unkC;

    void FUN_00983360();
    void FUN_00983480(const GASValue*);
    GASValue* FUN_00983FA0(GASValue*, GASEnvironment*, int);
    double FUN_00983A20(GASEnvironment*);
    void FUN_00983E30(GASEnvironment*, int);
    void FUN_00983F30(GASEnvironment*, RefObj**);
    RefObj** FUN_009839C0(RefObj**, GASEnvironment*, int);
    RefObj** FUN_00983980(RefObj**, GASEnvironment*, int) const;
    void FUN_009842C0(GASEnvironment*, GASValue*);
};
#pragma pack(pop)

// Adds two values as numbers, or concatenates them if either converts to a string.

__forceinline bool IsDigit(int c) { return isdigit(c) != 0; }
// Parses a signed decimal integer from a bounded UTF-16 string.

struct Key { int value; };
struct FUN_0090DA20_Type { bool Compare(const Key& other) const; };
struct FUN_00985930_Type {
    int unk0, unk4, unk8;
    FUN_0090DA20_Type unkC;
    float unk10;
    int unk14, unk18;
    int FUN_00985930(const FUN_00985930_Type& other) const;
};
// Compares the object's fields with another object's fields.

struct RefCountedObject;
void __fastcall FUN_00948990(RefCountedObject*);
struct RefBlock { int unk0, unk4; LONG refs; };
struct Callback;
struct CallbackVtable { void* unk0; void (__fastcall *release)(Callback*, int); };
struct Callback { int unk0, unk4; CallbackVtable* vtable; };
struct OwnedRefCountState : GRefCountBaseImpl {
    RefCountedObject* unk10; Callback* unk14;
    char pad18[0x28]; RefBlock* unk40; RefBlock* unk44;
    void FUN_009859F0();
};
// Releases reference-counted blocks and owned objects.

struct FUN_00985A50_this {
    int pad0[9];
    unsigned short unk24;
    char pad26[4];
    unsigned short unk2A;
    void Set(float value);
};
float FUN_00920110(float value);

double FUN_00920130(double);
float FUN_00920110(float);
typedef struct { char pad0[0x26]; unsigned short unk26; unsigned short unk28; unsigned short unk2A; } Fields;
// Sets a 16-bit field from a float, saturating at 65535.

class GFxTextParagraphFormat : public GRefCountBaseImpl {
public:
    GFxTextParagraphFormat(const GFxTextParagraphFormat& other);
    virtual ~GFxTextParagraphFormat();
    int unk10;
    short unk14;
    short unk16;
    short unk18;
    short unk1A;
    short unk1C;
    int unk20;
    int unk24;
    unsigned char unk28;
    short unk2A;
    void FUN_009A06C0(int* p) throw();
};

struct Node;
struct NodeVt {
    void (__thiscall *addRef)(Node* self);
    void (__fastcall *release)(Node* self, int flag);
};
struct Node {
    int unk0;
    int unk4;
    NodeVt* vt;
};

struct Handle {
    int a;
    int b;
    Node* node;
    Handle* Assign(const Handle& o);
};

// Copy-assigns a handle: copies two words, addrefs the new node, releases the old one.

// From src/ThirdParty_Scaleform/0x00985930_FUN_00985930.cpp
// FUNCTION: 0x00985930
int FUN_00985930_Type::FUN_00985930(const FUN_00985930_Type& other) const {
    if (unk4 == other.unk4 && unk14 == other.unk14 && unk8 == other.unk8 &&
        unkC.Compare(*(const Key*)&other.unkC) && unk10 == other.unk10 && unk18 == other.unk18)
        return 1;
    return 0;
}

// From src/ThirdParty_Scaleform/0x00985A50_FUN_00985A50.cpp
// FUNCTION: 0x00985A50
void FUN_00985A50_this::Set(float value) {
    long converted = (long)FUN_00920110(value);
    unk2A |= 2;
    unk24 = (unsigned short)converted;
}

// From src/ThirdParty_Scaleform/0x00985A80_FUN_00985A80.cpp
// FUNCTION: 0x00985A80
void __fastcall FUN_00985A80(Fields* self, void*, float value) {
    unsigned short result;
    if (value < FUN_00920130(65536.0)) {
        result = (unsigned short)FUN_00920110(value);
    } else {
        result = 0xffff;
    }
    self->unk2A |= 8;
    self->unk26 = result;
}

// From src/ThirdParty_Scaleform/0x00985CC0_FUN_00985CC0.cpp
// FUNCTION: 0x00985CC0
GFxTextParagraphFormat::GFxTextParagraphFormat(const GFxTextParagraphFormat& other)
    : unk10(0), unk14(other.unk14), unk16(other.unk16), unk18(other.unk18),
      unk1A(other.unk1A), unk1C(other.unk1C), unk20(other.unk20),
      unk24(other.unk24), unk28(other.unk28), unk2A(other.unk2A)
{
    FUN_009A06C0((int*)*(int*)((char*)&other + 0x10));
}

// From src/ThirdParty_Scaleform/0x00985F10_FUN_00985F10.cpp
// FUNCTION: 0x00985F10
Handle* Handle::Assign(const Handle& o)
{
    a = o.a;
    b = o.b;
    Node* n = o.node;
    if (n)
        n->vt->addRef(n);
    if (node)
        node->vt->release(node, 0);
    node = o.node;
    return this;
}

// From src/ThirdParty_Scaleform/0x00985FE0_FUN_00985FE0.cpp
// FUNCTION: 0x00985FE0
void FUN_00985FE0(int a, int b, int c) {
    FUN_00985200(a, *(int*)(a + 4), b, c);
}
