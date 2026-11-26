
class GFxEditTextCharacter {
public:
    class TextDocumentListener {
    public:
        void vfunction5(int value);
        void vfunction3(int first, int second);
    };
};

struct Ref;
struct RefOps { void (__fastcall *add)(Ref*); void (__fastcall *release)(Ref*, int); };
struct Ref { int unk0, unk4; RefOps* unk8; };
struct Value { Ref* ref; int unk4, unk8; };
struct Args { int a, b; Value value; };
typedef struct {
 void FUN_00927730(Args*);
 void FUN_009282A0(int, int, Value*);
} Context;
// Copies a value into an argument record and forwards it.

class GFxObj {
public:
    int pad0[8];
    unsigned int* field_0x20;
    unsigned int* FUN_009284E0();
};
namespace GMemory { void* __stdcall Alloc(unsigned int size); }

// Lazily allocates and returns the zeroed 12-byte state at +0x20.

struct Obj {
  void FUN_00925440(int, int);
  void FUN_009282A0(int, int, int*);
  void FUN_00928700(int, int, int*);
};

namespace GMemory { void __stdcall Free(void* ptr); }
struct Payload {
    void FUN_009244B0(int);
    void* value;
};
struct Owner {
    int pad0[8];
    Payload* unk20;
    void FUN_009287C0();
};

// Frees the object stored at +0x20 and its owned buffer, then clears the field.

struct ScaleformThing {
    char pad0[0xf0];
    void* unkF0;
};

void __fastcall FUN_00926310(void* object);
namespace GMemory { void __stdcall Free(void* ptr); }

// Releases the object stored at +0xf0 and clears the field.

namespace GMemory { void __stdcall Free(void*); }
struct GUnknown;
struct GUnknownVtable { void* unk0; void (__fastcall *unk4)(GUnknown*, int); };
struct GUnknown { int unk0; int unk4; GUnknownVtable* unk8; };
struct GArray { void* unk0; void FUN_00925040(int); };
struct GRecord { GUnknown* unk0; GArray unk4; };
// Releases the array, referenced object, and allocation when present.

struct FUN_009808A0_Class {
    int unk0, unk4, unk8;
    void FUN_009808A0();
};
struct FUN_00929AF0_Class {
    FUN_009808A0_Class* unk0;
    bool Equal(FUN_009808A0_Class** other, bool comparePointer);
};
// Compares wrapped pointers or their offset-8 fields, initializing the other field if needed.

void FUN_00983360();

struct FUN_0092A5A0 {
    unsigned char state;
    void* value;
    void Set(void* param);
};

// Stores the supplied value and marks the object as state 4.

class GMatrix2D {
public:
    void SetIdentity();
};

struct InitData {
    int unk00;
    int unk04;
    double unk08;
    double unk10;
    double unk18;
    GMatrix2D matrix;
};

struct FUN_0092A680_Target {
    int pad[0x23];
    unsigned short flags;
    void FUN_0092A680(char value);
};

// Sets or clears flag bit 11 at offset 0x8C.

// From src/ThirdParty_Scaleform/0x009281E0_FUN_009281E0.cpp
// FUNCTION: 0x009281E0
void GFxEditTextCharacter::TextDocumentListener::vfunction3(int first, int second) {
    vfunction5(first);
}

// From src/ThirdParty_Scaleform/0x009282A0_FUN_009282A0.cpp
// FUNCTION: 0x009282A0
void Context::FUN_009282A0(int a, int b, Value* value) {
 Args args;
 args.a = a;
 args.b = b;
 if (value->ref) value->ref->unk8->add(value->ref);
 args.value = *value;
 FUN_00927730(&args);
 if (args.value.ref) args.value.ref->unk8->release(args.value.ref, 0);
}

// From src/ThirdParty_Scaleform/0x009284E0_FUN_009284E0.cpp
// FUNCTION: 0x009284E0
unsigned int* GFxObj::FUN_009284E0() {
    if (field_0x20 == 0) {
        unsigned int* p = (unsigned int*)GMemory::Alloc(12);
        if (p != 0) {
            p[0] = 0;
            p[1] = 0;
            p[2] = 0;
        } else {
            p = 0;
        }
        field_0x20 = p;
    }
    return field_0x20;
}

// From src/ThirdParty_Scaleform/0x00928700_FUN_00928700.cpp
// FUNCTION: 0x00928700
void Obj::FUN_00928700(int a, int b, int* c) {
    FUN_00925440(a, b);
    FUN_009282A0(a, b, c);
}

// From src/ThirdParty_Scaleform/0x009287C0_FUN_009287C0.cpp
// FUNCTION: 0x009287C0
void Owner::FUN_009287C0()
{
    Payload* p = unk20;
    if (p != 0) {
        p->FUN_009244B0(0);
        if (p->value != 0)
            GMemory::Free(p->value);
        GMemory::Free(p);
    }
    unk20 = 0;
}

// From src/ThirdParty_Scaleform/0x00928AA0_FUN_00928AA0.cpp
// FUNCTION: 0x00928AA0
void __fastcall FUN_00928AA0(ScaleformThing* self)
{
    void* ptr = self->unkF0;
    if (ptr) {
        FUN_00926310(ptr);
        GMemory::Free(ptr);
    }
    self->unkF0 = 0;
}

// From src/ThirdParty_Scaleform/0x00928AD0_FUN_00928AD0.cpp
// FUNCTION: 0x00928AD0
void FUN_00928AD0(GRecord* p)
{
    if (p) {
        p->unk4.FUN_00925040(0);
        if (p->unk4.unk0) GMemory::Free(p->unk4.unk0);
        if (p->unk0) p->unk0->unk8->unk4(p->unk0, 0);
        GMemory::Free(p);
    }
}

// From src/ThirdParty_Scaleform/0x00929AF0_FUN_00929AF0.cpp
// FUNCTION: 0x00929AF0
bool FUN_00929AF0_Class::Equal(FUN_009808A0_Class** other, bool comparePointer) {
    if (comparePointer) return unk0 == *other;
    if ((*other)->unk8 == 0) (*other)->FUN_009808A0();
    return unk0->unk8 == (*other)->unk8;
}

// From src/ThirdParty_Scaleform/0x0092A5A0_FUN_0092A5A0.cpp
// FUNCTION: 0x0092A5A0
void FUN_0092A5A0::Set(void* param) {
    if (state >= 5) {
        FUN_00983360();
    }
    value = param;
    state = 4;
}

// From src/ThirdParty_Scaleform/0x0092A650_FUN_0092A650.cpp
// FUNCTION: 0x0092A650
InitData* __fastcall FUN_0092A650(InitData* self) {
    self->matrix.SetIdentity();
    self->unk18 = 0.0;
    self->unk04 = 0;
    self->unk10 = 100.0;
    self->unk00 = 0;
    self->unk08 = 100.0;
    return self;
}

// From src/ThirdParty_Scaleform/0x0092A680_FUN_0092A680.cpp
// FUNCTION: 0x0092A680
void FUN_0092A680_Target::FUN_0092A680(char value)
{
    if (value)
        flags |= 0x800;
    else
        flags &= 0xf7ff;
}
