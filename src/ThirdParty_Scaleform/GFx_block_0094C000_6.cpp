#include <stddef.h>
#include <string.h>
#include "gfx/GRefCount.h"
#include <windows.h>
#include "GFile.h"  // verified class header (tools/adopt.py)

class GFxConstShapeWithStyles {
public:
    int pad0[0x38 / 4];
    int unk38;
    int unk3C;
    int unk40;
    int unk44;
    void vfunction14(int* param1, int* param2, int* param3, int* param4);
};

// Copies four stored style values to the caller's output pointers.

class GFxShapeWithStyles {
public:
    int pad0[0x5c / 4];
    unsigned unk5C;
    unsigned unk60;
    int unk64;
    unsigned unk68;
    unsigned unk6C;
    void vfunction14(int* param1, int* param2, int* param3, int* param4);
};

// Returns the two style arrays and their counts, using null for empty arrays.

class GFxMovieRoot {
public:
    char pad0[0x24];
    struct {
        virtual void unk0();
        virtual void unk1();
        virtual void unk2();
        virtual void unk3();
        virtual void unk4();
        virtual void unk5();
        virtual void unk6();
        virtual void unk7();
        virtual void unk8();
        virtual void unk9();
        virtual void unk10();
        virtual void unk11();
        virtual void unk12();
        virtual void unk13();
        virtual void unk14();
        virtual void unk15();
        virtual void unk16();
        virtual void unk17();
        virtual void unk18();
        virtual void unk19();
        virtual void unk20();
        virtual void unk21();
        virtual void unk22();
        virtual void unk23();
        virtual void unk24();
        virtual void unk25();
        virtual void unk26();
        virtual void unk27();
        virtual void unk28();
        virtual void unk29();
        virtual void unk30();
        virtual void unk31();
        virtual void unk32();
        virtual void unk33();
        virtual void unk34();
        virtual void unk35();
        virtual void unk36();
        virtual void unk37();
        virtual void unk38();
        virtual void unk39();
        virtual void unk40();
        virtual void unk41();
        virtual void unk42();
        virtual void unk43();
        virtual void unk44();
        virtual void unk45();
        virtual void unk46();
        virtual void unk47();
        virtual void unk48();
        virtual void unk49();
        virtual void unk50();
        virtual void unk51();
        virtual void unk52();
        virtual void unk53();
        virtual void unk54();
        virtual void unk55();
        virtual void unk56();
        virtual void unk57();
        virtual void unk58();
        virtual void unk59();
        virtual void unk60();
        virtual void unk61();
        virtual void unk62();
        virtual void unk63();
        virtual unsigned int unk100();
    } *unk24;
    unsigned int FUN_0094D750();
};

// Forwards to slot 0x100 on the object at offset 0x24 when present.

int __cdecl FUN_0090B0D0(char*, size_t, const char*, ...);
struct FUN_009804B0Receiver { int FUN_009804B0(const char*); };
struct Result { int pad[3]; int refs; };
struct Owner { char pad[0x23c]; FUN_009804B0Receiver names; };
struct FUN_0094E0C0Receiver {
    char pad[0x9d4]; Owner* owner; char pad2[0x18]; unsigned counter;
    Result** FUN_0094E0C0(Result** out);
};
// Generates an instance name and returns its reference-counted entry.

class ScaleformTarget;
class ScaleformOwner { public: ScaleformTarget* Method(ScaleformTarget*); };
struct ScaleformTarget {
    void** unk0;
    int unk4;
    void** unk8;
};
class ScaleformCommand {
public:
    int unk0, unk4;
    ScaleformOwner* unk8;
    int unkC;
    int unk10[4];
    int unk20[3];
    int unk2C;
    int unk30[4];
    void FUN_0094E5F0(ScaleformTarget*);
};
typedef void (__fastcall *Begin)(ScaleformTarget*);
typedef void (__fastcall *End)(ScaleformTarget*, int);
typedef void (__thiscall *Call1)(ScaleformTarget*, int);
typedef void (__thiscall *Call2)(ScaleformTarget*, void*);
typedef void (__thiscall *Call3)(ScaleformTarget*, void*, void*);
typedef void (__thiscall *Call4)(ScaleformTarget*, int, void*);
// Dispatches the stored operation to the target returned by the owner.

struct Holder;
struct Child {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual Child* Find(int id);
};
struct Node;
struct NodeTable {
    void* unk0;
    void (__fastcall *fn)(Node*, int);
};
struct Node {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual void Attach(Holder* h);
    int unk4;
    NodeTable* table;
};
struct ScaleformObject {
    void FUN_009B3C00();
};
struct Holder {
    char pad0[0x10];
    Child child;
    char pad1[0x9d0 - 0x14];
    ScaleformObject* obj;
    char pad2[0xae9 - 0x9d4];
    bool flag;
    void FUN_0094EAB0(bool b);
};

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct RCPtr { int* p; void FUN_0090F560(const unsigned short*, int); void FUN_0090F610(const char*, int); };
int** __fastcall FUN_0090F280(int**);


void FUN_00930B10(unsigned char*, int, RCPtr*);
// Reads text from a file, detects its encoding, and converts it into the output.

typedef bool (__thiscall *CheckFn)(void*);
typedef void (__thiscall *ActionFn)(void*, int, int, void*);
typedef struct { void** vtable; } Interface;
// Checks the secondary interface and forwards a request through the containing object.

struct RefCounted { int pad[3]; int refs; };
struct CopyRecord {
    int first;
    RefCounted* second;
    int third;
    CopyRecord& operator=(const CopyRecord& other);
};
// Copies the record and increments the referenced object's count.

struct Object;
struct Ops { void (__fastcall *add)(Object*); void (__fastcall *release)(Object*, int); };
struct Object { int unk0, unk4; Ops* unk8; };
// Swaps two reference-counted object pointers.

struct GFxLoadQueueEntryMT_LoadMovie {
    int pad0[5];
    int unk14;
    bool vfunction3();
};

bool __fastcall FUN_0094F6E0(int self);

// From src/ThirdParty_Scaleform/0x0094CB10_FUN_0094CB10.cpp
// FUNCTION: 0x0094CB10
void GFxConstShapeWithStyles::vfunction14(int* param1, int* param2, int* param3, int* param4) {
    *param1 = unk38;
    *param2 = unk40;
    *param3 = unk3C;
    *param4 = unk44;
}

// From src/ThirdParty_Scaleform/0x0094CDF0_FUN_0094CDF0.cpp
// FUNCTION: 0x0094CDF0
void GFxShapeWithStyles::vfunction14(int* param1, int* param2, int* param3, int* param4)
{
    *param2 = unk60;
    *param4 = unk6C;
    int value;
    if (unk60 > 0)
        value = unk5C;
    else
        value = 0;
    *param1 = value;
    *param3 = unk6C > 0 ? unk68 : 0;
}

// From src/ThirdParty_Scaleform/0x0094D750_FUN_0094D750.cpp
// FUNCTION: 0x0094D750
unsigned int GFxMovieRoot::FUN_0094D750()
{
    if (unk24) return unk24->unk100();
    return 0;
}

// From src/ThirdParty_Scaleform/0x0094E0C0_FUN_0094E0C0.cpp
// FUNCTION: 0x0094E0C0
Result** FUN_0094E0C0Receiver::FUN_0094E0C0(Result** out) {
    unsigned n = ++counter;
    char name[48] = {0};
    FUN_0090B0D0(name, 48, "instance%u", n);
    Owner* p = owner;
    *out = (Result*)p->names.FUN_009804B0(name);
    ++(*out)->refs;
    return out;
}

// From src/ThirdParty_Scaleform/0x0094E5F0_FUN_0094E5F0.cpp
// FUNCTION: 0x0094E5F0
void ScaleformCommand::FUN_0094E5F0(ScaleformTarget* p) {
    if (unk8) {
        ScaleformTarget* t = unk8->Method(p);
        if (t) {
            ((Begin)t->unk8[0])(t);
            switch (unk4) {
            case 1: ((Call1)t->unk0[68])(t, unkC); break;
            case 2: ((Call2)t->unk0[69])(t, unk10); break;
            case 3: ((Call3)t->unk0[70])(t, unk20, unk30); break;
            case 4: ((Call4)t->unk0[71])(t, unk2C, unk30); break;
            }
            ((End)t->unk8[1])(t, 0);
        }
    }
}

// From src/ThirdParty_Scaleform/0x0094EAB0_FUN_0094EAB0.cpp
// FUNCTION: 0x0094EAB0
void Holder::FUN_0094EAB0(bool b)
{
    if (!b)
        obj->FUN_009B3C00();
    Child* c = &child;
    flag = b;
    Node* n = (Node*)c->Find(0x1a);
    if (n) {
        n->Attach(this);
        n->table->fn(n, 0);
    }
}

// From src/ThirdParty_Scaleform/0x0094EFC0_FUN_0094EFC0.cpp
// FUNCTION: 0x0094EFC0
bool FUN_0094EFC0(GFile* file, RCPtr* out, int* size) {
 *size = ((int (__thiscall *)(GFile*))(*(void***)file)[6])(file);
 if (!*size) return false;
 RCPtr str;
 FUN_0090F280(&str.p);
 unsigned short* data = (unsigned short*)GMemory::Alloc(*size);
 ((void (__thiscall *)(GFile*, void*, int))(*(void***)file)[10])(file, data, *size);
 int length = *size;
 unsigned short bom = *data;
 if (bom == 0xfeff) {
  unsigned short* p = data + 1;
  int n = length / 2 - 1;
  for (int i=0; i<n; ++i) { p[i] = p[i]; }
  str.FUN_0090F560(p, n);
 } else if (bom == 0xfffe) {
  unsigned short* p = data + 1;
  int n = length / 2 - 1;
  for (int i=0; i<n; ++i) p[i] = (p[i] << 8) | (p[i] >> 8);
  str.FUN_0090F560(p, n);
 } else {
  char* p = (char*)data;
  if (length > 2 && (unsigned char)p[0] == 0xef && (unsigned char)p[1] == 0xbb && (unsigned char)p[2] == 0xbf) str.FUN_0090F610(p + 3, length - 3);
  else str.FUN_0090F610(p, length);
 }
 FUN_00930B10((unsigned char*)(str.p+3), *str.p & 0x7fffffff, out);
 GMemory::Free(data);
 int* release = str.p;
 if (InterlockedExchangeAdd((LONG*)(release+2), -1) - 1 == 0) GMemory::Free(release);
 return true;
}

// From src/ThirdParty_Scaleform/0x0094F110_FUN_0094F110.cpp
// FUNCTION: 0x0094F110
void FUN_0094F110(Interface* p, int value, int extra)
{
    char* object = p ? (char*)p - 0x14 : 0;
    char* secondary = object + 0x14;
    char* base = secondary ? secondary - 0x14 : 0;
    Interface* iface = (Interface*)(base + 0x14);
    if (((CheckFn)iface->vtable[1])(iface))
        ((ActionFn)((Interface*)object)->vtable[1])(object, 0x20, value, &extra);
}

// From src/ThirdParty_Scaleform/0x0094F160_FUN_0094F160.cpp
// FUNCTION: 0x0094F160
CopyRecord& CopyRecord::operator=(const CopyRecord& other) {
    first = other.first;
    second = other.second;
    ++second->refs;
    third = other.third;
    return *this;
}

// From src/ThirdParty_Scaleform/0x0094F180_FUN_0094F180.cpp
// FUNCTION: 0x0094F180
void FUN_0094F180(Object** a, Object** b) {
    if (*a) (*a)->unk8->add(*a);
    Object* t = *a;
    if (*b) (*b)->unk8->add(*b);
    if (*a) (*a)->unk8->release(*a, 0);
    *a = *b;
    if (t) t->unk8->add(t);
    if (*b) (*b)->unk8->release(*b, 0);
    *b = t;
    if (t) t->unk8->release(t, 0);
}

// From src/ThirdParty_Scaleform/0x0094F790_FUN_0094F790.cpp
// FUNCTION: 0x0094F790
bool GFxLoadQueueEntryMT_LoadMovie::vfunction3() {
    return FUN_0094F6E0(unk14);
}
