#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <intrin.h>

extern "C" int __cdecl printf(const char*, ...);
extern void** DAT_00C1D9E0;
typedef void (__thiscall *FeslRelease)(void**, void*, int);
extern char DAT_00C1D9ED;
extern void* DAT_00BF1080;
extern void* DAT_00BF1600;
extern const char* DAT_00BF1604;
extern int DAT_00BF1608;
extern void* DAT_00BF160C;
extern const char* DAT_00BF1610;
extern int DAT_00BF1614;
extern void* DAT_00BF1618;
extern const char* DAT_00BF161C;
extern int DAT_00BF1620;
extern void* DAT_00BF1624;
extern const char* DAT_00BF1628;
extern int DAT_00BF162C;
extern void* DAT_00BF1630;
extern const char* DAT_00BF1634;
extern int DAT_00BF1638;
extern void* DAT_00BF163C;
extern const char* DAT_00BF1640;
extern int DAT_00BF1644;
extern void* DAT_00BF1648;
extern const char* DAT_00BF164C;
extern int DAT_00BF1650;
extern void* DAT_00BF1654;
extern const char* DAT_00BF1658;
extern int DAT_00BF165C;
extern void* DAT_00BF1660;
extern const char* DAT_00BF1664;
extern int DAT_00BF1668;
extern void* DAT_00BF166C;
extern const char* DAT_00BF1670;
extern int DAT_00BF1674;
extern void* DAT_00BF1678;
extern const char* DAT_00BF167C;
extern int DAT_00BF1680;
extern void* DAT_00BF1684;
extern const char* DAT_00BF1688;
extern int DAT_00BF168C;
extern void* DAT_00BF1690;
extern const char* DAT_00BF1694;
extern int DAT_00BF1698;
extern int DAT_00AE1A28;

#pragma pack(push, 1)
class FeslObject {
public:
    char pad0[0xb9];
    unsigned data[9];
    unsigned char active;
    unsigned char FUN_00420B70(unsigned* out);
};
#pragma pack(pop)

struct Node {
    Node* next;
    Node* child;
    Node* parent;
};

// Detaches a node from its current parent and links it into another position.

extern "C" int __cdecl printf(const char*, ...);
struct FeslNode { int unk0, unk4; FeslNode* unk8; };
struct FeslAllocator {
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3();
 virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7();
 virtual void Free(void*, int);
};
extern FeslAllocator* DAT_00c1d9e0;
// Frees every linked node in each bucket and clears the bucket.

struct TagFieldOwner { int FUN_0041FC40(const char*); };
struct Fields { TagFieldOwner* owner; int index; };
namespace DirtySDK { int TagFieldGetString(int, char*, int, const char*); int TagFieldGetNumber(int, int); }
__forceinline bool ReadString(TagFieldOwner* owner, const char* key, char* out, int length) {
    int value = owner->FUN_0041FC40(key);
    if (value) { DirtySDK::TagFieldGetString(value, out, length, ""); return true; }
    out[0] = 0;
    return false;
}
__forceinline int ReadNumber(TagFieldOwner* owner, const char* key, int def) {
    int value = owner->FUN_0041FC40(key);
    return value ? DirtySDK::TagFieldGetNumber(value, def) : def;
}
// Reads the next error field and its error number.

struct InputTag { int* FUN_0041FC40(const char* name); };
namespace DirtySDK { int TagFieldGetNumber(int* field, int zero); }
struct ZeroPair { int a; int b; };
struct TagNumber { void* input; int value; int number; TagNumber* FUN_00421A30(void* input); };
// Initializes a tag lookup and its numeric value from names.[].

// Stores its argument at +0, looks up the "personas.[]" tag field in it and records the
// field's number at +8 (0 when the lookup fails). Returns this.
// Class name is a placeholder: no evidence in the exe for the class itself.

namespace DirtySDK {
int TagFieldGetNumber(void* tag, int index);
}

struct FeslTagHolder {
    void* ptr;      // +0
    int unk4;       // +4
    int count;      // +8

    FeslTagHolder* FUN_00421AE0(void* p);
    void* FUN_0041FC40(const char* name);   // address library has no name yet
};

struct TagField { int FUN_0041FC40(const char* name); };
namespace DirtySDK { int TagFieldGetNumber(int value, int defaultValue); }
struct Result { int value; TagField* field; Result* FUN_00421D00(TagField*); };
// Initializes the value from the userInfo tag field.

namespace Fesl {
struct FeslDateTime { virtual void vf00(); __forceinline FeslDateTime() {} };
}
// Initializes date and time fields and their embedded polymorphic object.

namespace DirtySDK {
int TagFieldGetNumber(void *tag, int dflt);
}

class FeslTagOwner {
public:
    void *FUN_0041fc40(const char *name);
};

class FeslChunkFlag {
public:
    FeslTagOwner *m_owner;
    int m_pad;
    bool m_flag;
    FeslChunkFlag(FeslTagOwner *owner);
};

// From src/ThirdParty_Fesl/0x00420B70_FUN_00420B70.cpp
// FUNCTION: 0x00420B70
unsigned char FeslObject::FUN_00420B70(unsigned* out) {
    if (out != 0 && active != 0) memcpy(out, data, 36);
    return active;
}

// From src/ThirdParty_Fesl/0x004211B0_FUN_004211B0.cpp
// FUNCTION: 0x004211B0
Node* FUN_004211B0(Node* node, Node* other)
{
    Node* child = node->child;
    node->child = child->next;
    if (child->next != 0)
        child->next->parent = node;
    child->parent = node->parent;
    if (node == other) {
        child->next = node;
        node->parent = child;
        return child;
    }
    Node* parent = node->parent;
    if (node == parent->next) {
        parent->next = child;
        child->next = node;
        node->parent = child;
        return other;
    }
    parent->child = child;
    child->next = node;
    node->parent = child;
    return other;
}

// From src/ThirdParty_Fesl/0x00421420_FUN_00421420.cpp
// FUNCTION: 0x00421420
void __stdcall FUN_00421420(FeslNode** buckets, unsigned count) {
 for (unsigned i = 0; i < count; ++i) {
  FeslNode* node = buckets[i];
  while (node) {
   FeslNode* current = node;
   node = node->unk8;
   if (!DAT_00c1d9e0) printf("no FESL allocator defined\n");
   if (DAT_00c1d9e0) DAT_00c1d9e0->Free(current, 0);
   else free(current);
  }
  buckets[i] = 0;
 }
}

// From src/ThirdParty_Fesl/0x004215A0_FUN_004215A0.cpp
// FUNCTION: 0x004215A0
void __fastcall FUN_004215A0(void* owner, void*, void* p, int unused) {
    if (p && p != *(void**)((char*)owner + 0x10)) {
        if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0) ((FeslRelease*)(*DAT_00C1D9E0))[8](DAT_00C1D9E0, p, 0);
        else free(p);
    }
}

// From src/ThirdParty_Fesl/0x00421970_FUN_00421970.cpp
// FUNCTION: 0x00421970
bool __fastcall FUN_00421970(Fields* self, void*, char* name, int* error, int size)
{
    int storage[16];
    char* buf = (char*)storage;
    sprintf(buf, "errorContainer.%d.fieldName", self->index);
    if (ReadString(self->owner, buf, name, size)) {
        sprintf(buf, "errorContainer.%d.fieldError", self->index);
        *error = ReadNumber(self->owner, buf, -1);
        ++self->index;
        return true;
    }
    self->index = 0;
    return false;
}

// From src/ThirdParty_Fesl/0x00421A30_FUN_00421A30.cpp
// FUNCTION: 0x00421A30
TagNumber* TagNumber::FUN_00421A30(void* input) {
    this->input = input;
    int* field = ((InputTag*)input)->FUN_0041FC40("names.[]");
    if (field) {
        this->number = DirtySDK::TagFieldGetNumber(field, 0);
        this->value = 0;
    } else {
        ZeroPair zero = {};
        this->number = zero.a; _ReadWriteBarrier();
        this->value = zero.b;
    }
    return this;
}

// From src/ThirdParty_Fesl/0x00421AE0_FUN_00421AE0.cpp
// FUNCTION: 0x00421AE0
FeslTagHolder* FeslTagHolder::FUN_00421AE0(void* p) {
    this->ptr = p;
    void* tag = ((FeslTagHolder*)p)->FUN_0041FC40("personas.[]");
    this->count = tag ? DirtySDK::TagFieldGetNumber(tag, 0) : 0;
    this->unk4 = 0;
    return this;
}

// From src/ThirdParty_Fesl/0x00421D00_FUN_00421D00.cpp
// FUNCTION: 0x00421D00
Result* Result::FUN_00421D00(TagField* field) {
    value = 0;
    this->field = field;
    int v = field->FUN_0041FC40("userInfo.[]");
    value = v ? DirtySDK::TagFieldGetNumber(v, 0) : 0;
    return this;
}

// From src/ThirdParty_Fesl/0x00421E40_FUN_00421E40.cpp
// FUNCTION: 0x00421E40
void FUN_00421E40() {
 if (!DAT_00C1D9ED) {
  DAT_00BF1600 = DAT_00BF1080;
  DAT_00BF1604 = "GetOwnerAchievements";
  DAT_00BF1608 = 0;
  DAT_00BF160C = DAT_00BF1080;
  DAT_00BF1610 = "GetOwnerAchievementsByGroup";
  DAT_00BF1614 = 0;
  DAT_00BF1618 = DAT_00BF1080;
  DAT_00BF161C = "GetAchievementDefinitions";
  DAT_00BF1620 = 0;
  DAT_00BF1624 = DAT_00BF1080;
  DAT_00BF1628 = "GetAchievementDefinitionsByGroup";
  DAT_00BF162C = 0;
  DAT_00BF1630 = DAT_00BF1080;
  DAT_00BF1634 = "GetAchievementGroupDefinitions";
  DAT_00BF1638 = 0;
  DAT_00BF163C = DAT_00BF1080;
  DAT_00BF1640 = "GetAchievementHistories";
  DAT_00BF1644 = 0;
  DAT_00BF1648 = DAT_00BF1080;
  DAT_00BF164C = "GetAchievementHistoriesByGroup";
  DAT_00BF1650 = 0;
  DAT_00BF1654 = DAT_00BF1080;
  DAT_00BF1658 = "SetAchievements";
  DAT_00BF165C = 0;
  DAT_00BF1660 = DAT_00BF1080;
  DAT_00BF1664 = "UnsetAchievements";
  DAT_00BF1668 = 0;
  DAT_00BF166C = DAT_00BF1080;
  DAT_00BF1670 = "SynchAchievements";
  DAT_00BF1674 = 0;
  DAT_00BF1678 = DAT_00BF1080;
  DAT_00BF167C = "EvalAchievements";
  DAT_00BF1680 = 0;
  DAT_00BF1684 = DAT_00BF1080;
  DAT_00BF1688 = "EvalAchievementsByGroup";
  DAT_00BF168C = 0;
  DAT_00BF1690 = DAT_00BF1080;
  DAT_00BF1694 = "AchievementStatusChange";
  DAT_00BF1698 = 0;
  DAT_00C1D9ED = 1;
 }
}

// From src/ThirdParty_Fesl/0x00421FB0_FUN_00421FB0.cpp
// FUNCTION: 0x00421FB0
void* __fastcall FUN_00421FB0(char* p) {
    *(volatile int*)(p+0x20)=0; *(volatile int*)(p+0x24)=0; *(volatile int*)(p+0x28)=0;
    ((volatile char*)p)[0x38]=1; ((volatile char*)p)[0x39]=1; *(short*)(p+0x3a)=0x7b2;
    ((Fesl::FeslDateTime*)(p+0x34))->Fesl::FeslDateTime::FeslDateTime();
    p[0x3c]=0; p[0x3d]=0; p[0x3e]=0; p[0]=0; *(int*)(p+0x30)=0; p[0x40]=0;
    return p;
}

// From src/ThirdParty_Fesl/0x00422100_FUN_00422100.cpp
// FUNCTION: 0x00422100
unsigned char* __fastcall FUN_00422100(unsigned char* p) {
    *(int**)(p + 0x20) = &DAT_00AE1A28;
    p[0x28] = 0;
    p[0x48] = 0;
    *(int*)(p + 0x68) = 0;
    *(int*)(p + 0x24) = 0;
    p[0] = 0;
    return p;
}

// From src/ThirdParty_Fesl/0x00422230_FUN_00422230.cpp
// FUNCTION: 0x00422230
FeslChunkFlag::FeslChunkFlag(FeslTagOwner *owner)
{
    m_owner = owner;
    m_pad = 0;
    void *tag = owner->FUN_0041fc40("nextChunkFlag");
    int value = (tag != 0) ? DirtySDK::TagFieldGetNumber(tag, 0) : 0;
    m_flag = value != 0;
}
