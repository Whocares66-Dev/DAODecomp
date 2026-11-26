#include "Physics/ISimulatable.h"  // verified class header (tools/adopt.py)
#include <new>
#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

void operator delete(void*);

struct FeslObject {
    int pad0[3];
    unsigned short unk0C;
    void FUN_00424000(unsigned short value);
};

struct FeslUnknown {
    int pad[3];
    unsigned short unkC;
    unsigned short unkE;
    void Set2(unsigned short value);
};

namespace Graphics {

}

namespace Physics {
class JointPrototype : public Graphics::IMemoryFootprint {
public:
    JointPrototype();
    virtual void CreateJoint() = 0;
    virtual void Clone() = 0;
    virtual ~JointPrototype();
    JointPrototype* ScalarDeletingDtor(unsigned flags);
};
}

struct Logger {
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
 virtual void print(const char*);
 virtual void format(int, const char*, ...);
};
extern Logger* DAT_00c1d9e8;
struct TitleInfo { int unk0, unk4, unk8, unkc; char unk10[0x20]; char unk30[0x28]; char unk58[0x10]; char unk68[0x10]; char unk78[10]; bool unk82; };
// Prints the title information through the global logger.

struct FeslAllocator { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void* allocate(unsigned, int); };
extern FeslAllocator* DAT_00C1D9E0;
extern void* PTR_FUN_00AE2668[];
struct Receiver {
    void FUN_0041F530(void*);
    void FUN_004241F0();
};
static __forceinline int* Init(int* p) { p[1] = 0; p[2] = 0; p[0] = (int)PTR_FUN_00AE2668; return p; }
// Allocates and initializes a small object, then passes it to the receiver.

extern int DAT_00AE19D0;
typedef struct {
    void* unk00; int unk04; short unk08; short pad0a; unsigned char* unk0c; int unk10; int unk14; int unk18; int unk1c; int unk20; int unk24; int unk28; unsigned char unk2c; char pad2d[3]; int unk30; int unk34; int unk38; unsigned char unk3c;
    void* FUN_00424460(unsigned char* p, int value);
} FeslFields;
// Initializes fields and conditionally clears the output byte.

struct FUN_004244C0_Class
{
    void Init();
};
void FUN_0041F960();

// Forwards initialization, then installs the class vftable.

struct Node { int pad0; int key; Node* next; int value; };
struct Owner {
    int pad0[5]; unsigned count; int pad18[6]; Node* head; int pad34[2];
    int FUN_00424530(int key, unsigned index);
};
int FUN_00420510(int, int*, int);
// Calls the helper for each node when the destination and index are valid.

namespace DirtySDK { void __cdecl TagFieldGetString(int, char*, int, const char*); }
class TagFieldOwner {
public:
    int FUN_0041FC40(const char* key);
    __int64 FUN_00424630(const char* key, __int64 value);
};
// Reads a 64-bit value from a tag, retaining the default if absent.

struct UnnamedRecord { const char* unk0; const char* unk4; };
struct FUN_00424FC0_Type;
extern UnnamedRecord DAT_00BF17C8, DAT_00BF172C, DAT_00BF1738, DAT_00BF1744;
class FUN_00424FC0_Class {
public:
 FUN_00424FC0_Type* FUN_004209A0(UnnamedRecord*);
 FUN_00424FC0_Type* FUN_00424A80(const char*);
};
// Finds the record matching a name.

struct Arguments { int a, b; volatile int c; int d, e, f; };
typedef struct {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2(int, Arguments*, int, int);
} Interface;
__forceinline Arguments* init(Arguments* p, int b) {
    p->c = 0; p->a = 0; p->b = 0; p->d = 0; p->e = 0; p->f = 0; p->c = b; return p;
}
// Builds an argument block and forwards it through virtual slot 2.

// From src/ThirdParty_Fesl/0x00424000_FUN_00424000.cpp
// FUNCTION: 0x00424000
void FeslObject::FUN_00424000(unsigned short value) {
    unk0C = value;
}

// From src/ThirdParty_Fesl/0x00424020_FUN_00424020.cpp
// FUNCTION: 0x00424020
void FeslUnknown::Set2(unsigned short value) { unkE = value; }

// From src/ThirdParty_Fesl/0x004240A0_FUN_004240A0.cpp
// FUNCTION: 0x004240A0
Physics::ISimulatable* Physics::ISimulatable::DeletingDestructor(unsigned char flags) {
    this->ISimulatable::~ISimulatable();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// From src/ThirdParty_Fesl/0x004240C0_FUN_004240C0.cpp
// FUNCTION: 0x004240C0
Physics::JointPrototype* Physics::JointPrototype::ScalarDeletingDtor(unsigned flags)
{
    this->JointPrototype::~JointPrototype();
    if (flags & 1)
        ::operator delete(this);
    return this;
}

// From src/ThirdParty_Fesl/0x004240E0_FUN_004240E0.cpp
// FUNCTION: 0x004240E0
void __fastcall FUN_004240E0(TitleInfo* p) {
 Logger* log = DAT_00c1d9e8;
 log->print("  TitleInfo:\n");
 log->format(0, "\tclientVersion: \"%s\"\n", p->unk68);
 log->format(0, "\tSKU: \"%s\"\n", p->unk10);
 const char* platform;
 switch (p->unk8) { case 0: platform = "PC"; break; case 1: platform = "XBOX360"; break; case 2: platform = "PS3"; break; default: platform = "PC"; }
 log->format(0, "\tplatformOverride: \"%s\"  (Actual Platform: \"%s\")\n", platform, "PC");
 log->format(0, "\t360TitleId: %d (0x%x)\n", p->unk4, p->unk4);
 log->format(0, "\tPS3TitleId: \"%s\"\n", p->unk58);
 log->format(0, "\tPS3CommunicationId: \"%s\"\n", p->unk78);
 log->format(0, "\tPS3SPID: \"%s\"\n", p->unk30);
 log->format(0, "\tPS3ContentMinimumAge: %d\n", p->unkc);
 log->format(0, "\tXb360MultiSessionsCheck: %s\n", p->unk82 ? "YES" : "NO");
}

// From src/ThirdParty_Fesl/0x004241F0_FUN_004241F0.cpp
// FUNCTION: 0x004241F0
void Receiver::FUN_004241F0() {
    if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
    int* p;
    if (DAT_00C1D9E0) p = (int*)DAT_00C1D9E0->allocate(12, 0);
    else p = (int*)malloc(12);
    FUN_0041F530(p ? Init(p) : 0);
}

// From src/ThirdParty_Fesl/0x00424460_FUN_00424460.cpp
// FUNCTION: 0x00424460
void* FeslFields::FUN_00424460(unsigned char* p, int value) {
    FeslFields* self = this;

    self->unk00 = &DAT_00AE19D0;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk0c = p;
    self->unk10 = value;
    self->unk14 = 0;
    self->unk24 = 0;
    self->unk20 = 0;
    self->unk1c = 0;
    self->unk18 = 0;
    if (p) *p = 0;
    self->unk28 = 4;
    self->unk2c = 0;
    self->unk34 = 0;
    self->unk30 = 0;
    self->unk38 = 1;
    self->unk3c = 0;
    return self;
}

// From src/ThirdParty_Fesl/0x004244C0_FUN_004244C0.cpp
// FUNCTION: 0x004244C0
void FUN_004244C0_Class::Init()
{
    FUN_0041F960();
    *(int*)this = 0x00AE5558;
}

// From src/ThirdParty_Fesl/0x00424530_FUN_00424530.cpp
// FUNCTION: 0x00424530
int Owner::FUN_00424530(int key, unsigned index) {
    if (head != 0) {
        if (key == 0 || index < count) return 0;
        {
            Node* node = head;
            do {
                Node* next = node->next;
                FUN_00420510(node->key, &node->value, key);
                node = next;
            } while (node != 0);
            return key;
        }
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x00424630_FUN_00424630.cpp
// FUNCTION: 0x00424630
__int64 TagFieldOwner::FUN_00424630(const char* key, __int64 value) {
    __int64 result = value;
    int text[16];
    int tag = FUN_0041FC40(key);
    if (tag) {
        DirtySDK::TagFieldGetString(tag, (char*)text, 64, "");
        sscanf((char*)text, "%I64d", &result);
    }
    return result;
}

// From src/ThirdParty_Fesl/0x00424A80_FUN_00424A80.cpp
// FUNCTION: 0x00424A80
FUN_00424FC0_Type* FUN_00424FC0_Class::FUN_00424A80(const char* name) {
 if (!strcmp(name, DAT_00BF17C8.unk4)) return FUN_004209A0(&DAT_00BF17C8);
 if (!strcmp(name, DAT_00BF172C.unk4)) return FUN_004209A0(&DAT_00BF172C);
 if (!strcmp(name, DAT_00BF1738.unk4)) return FUN_004209A0(&DAT_00BF1738);
 if (!strcmp(name, DAT_00BF1744.unk4)) return FUN_004209A0(&DAT_00BF1744);
 return 0;
}

// From src/ThirdParty_Fesl/0x00424EC0_FUN_00424EC0.cpp
// FUNCTION: 0x00424EC0
void __fastcall FUN_00424EC0(Interface* self, void*, int a, int b, int c, int d) {
    Arguments args;
    self->slot2(a, init(&args, b), c, d);
}
