#include <windows.h>
#include <string.h>
#include "Physics/SphereShapePrototype.h"

namespace Fesl {
struct FeslDate {
    void FeslDate_Constructor_or_Destructor();
    FeslDate* next;
    FeslDate* prev;
};
}
struct FeslContainer {
    int pad[37];
    Fesl::FeslDate date;
    void Init();
};

namespace Fesl {
class Allocator { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void* Allocate(int, int); static Allocator* GetInstance(); };
}
class FeslObject { public: virtual void v0(); virtual int Get(); };
class FeslCollection { public: virtual void v0(); virtual int Count(); virtual void v2(); virtual FeslObject* At(int); char pad[12]; };
class FeslContext { public:
 char pad[0x60]; FeslCollection a; FeslCollection b; char pad80[0x60]; char* begin; char* end;
 void FUN_0043FB30(); void FUN_0043B6F0(); void FUN_00440600(int**, int*);
};
// Collects values from two collections into an allocated array.

// Find-or-insert: looks the key up with FUN_004388A0; if it is found returns (node, false),
// otherwise inserts through the member FUN_004406F0 and returns (new node, true). Returns the pair via a hidden buffer.

struct Range;
struct FUN_00438690_Obj;

struct Pair {
    FUN_00438690_Obj* first;
    bool second;
};

bool FUN_00438210(const Range* a, const Range* b);
FUN_00438690_Obj* FUN_004388A0(FUN_00438690_Obj* head, FUN_00438690_Obj* end, const Range* key, unsigned char flag);

struct FUN_004408B0_Obj {
    FUN_00438690_Obj* head;   // +0
    FUN_00438690_Obj* end;    // +4
    char pad8[8];
    unsigned char flag10;     // +0x10

    FUN_00438690_Obj* FUN_004406F0(FUN_00438690_Obj* pos, const Range* key);
    Pair FUN_004408B0(const Range* key);
};

// Copy-assigns a range of 100-byte elements (std::copy of an element type), returns the end of the destination.
struct Input;
struct Sub50 {
    char pad[0x10];
    Sub50* FUN_0043FD80(const Sub50* other);
};
struct Owner {
    char pad[0x3c];
    Owner* FUN_0043C190(const Input* other);
};
struct Elem {
    char* first;
    char* last;
    int unk8;
    int unkC;
    Owner owner;       // 0x10
    int unk4C;
    Sub50 sub;         // 0x50
    char flag;         // 0x60
    char pad3[3];

    Elem* FUN_0042A250(char* first, char* last);
};

#pragma pointers_to_members(full_generality, multiple_inheritance)
struct FeslFields { int data[16]; void* FUN_00424460(unsigned char*, int); void FUN_004244C0(); };
struct Service;
struct Manager { virtual void* v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual Service* v24(); };
struct Request { virtual void v0(); virtual void v1(); virtual void v2(void*, const struct Callback&, int, int); };
struct Service { virtual Request* v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(FeslFields*, int, int, int); };
extern Manager* DAT_00C1D9E4;
void FUN_00431FA0();
void FUN_00441B90();
struct FUN_00441FE0_Class { void FUN_00441FE0(); void FUN_00441B90(); };
struct FUN_004244C0_Class { void Init(); };
typedef void (FUN_00441FE0_Class::*Method)();
struct Callback { void (*a)(); void* b; union { Method method; int data[4]; }; Callback(FUN_00441FE0_Class* p, Method m) { memset(data, 0, sizeof(data)); a = FUN_00431FA0; b = p; method = m; } };
struct Buffer { int data[32]; };
// Initializes a fields buffer and submits a request with callbacks.

struct Key { bool FUN_004424F0(const Key*); };
struct Node { Node* left; Node* right; int unk8; int unkC; Key key; };
struct FeslTree {
    int unk0;
    Node sentinel;
    Node** FUN_00442250(Node** out, Key* key);
};
// Finds the matching node in the tree or returns its sentinel.

extern int DAT_00AE5858;
struct FUN_004424B0 {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    FUN_004424B0(int a, int b, int c, int d);
};

struct FeslValue {
    int unk0, unk4;
    __int64 unk8;
    __int64 unk10;
    bool FUN_004424F0(const FeslValue& other);
};
// Compares the two pairs of signed 64-bit values.

struct Unnamed_00442770_entry {
    virtual void unk00();
    virtual const char* unk04();
};
struct Unnamed_00442770_node {
    virtual void unk00();
    virtual Unnamed_00442770_entry* unk04();
    Unnamed_00442770_node* next;
};
struct Unnamed_00442770 {
    char pad0[0x18];
    Unnamed_00442770_node* head;
    Unnamed_00442770_entry* FUN_00442770(const char* name);
};
// Finds an entry whose name matches the supplied string.

struct FeslNode { virtual void f0(); virtual unsigned char* f1(); };
struct FeslList;
void __fastcall FUN_00420D60(FeslList*);
struct FeslList {
    int unk0, unk4, unk8, unkC, unk10;
    FeslNode* unk14;
    int unk18, unk1C;
    FeslList* nested() { return (FeslList*)((char*)this + 0x20); }
    void FUN_004425C0(unsigned char*, char);
    void FUN_004428E0();
};
// Clears the list and releases its contents.

// From src/ThirdParty_Fesl/0x00440430_FUN_00440430.cpp
// FUNCTION: 0x00440430
void FeslContainer::Init() {
    Fesl::FeslDate* p = &date;
    p->FeslDate_Constructor_or_Destructor();
    p->next = p;
    p->prev = p;
}

// From src/ThirdParty_Fesl/0x00440600_FUN_00440600.cpp
// FUNCTION: 0x00440600
void FeslContext::FUN_00440600(int** out, int* count) {
 FUN_0043FB30(); FUN_0043B6F0();
 *count = (end - begin) / 100;
 int* result = (int*)Fesl::Allocator::GetInstance()->Allocate(*count * 4, 2);
 int i = 0;
 for (; i < a.Count(); ++i) result[i] = a.At(i)->Get();
 int j = 0;
 for (; j < b.Count(); ++j) result[i+j] = b.At(j)->Get();
 *out = result;
}

// From src/ThirdParty_Fesl/0x004408B0_FUN_004408B0.cpp
// FUNCTION: 0x004408B0
Pair FUN_004408B0_Obj::FUN_004408B0(const Range* key)
{
    Pair r;
    FUN_00438690_Obj* last = end;
    FUN_00438690_Obj* node = FUN_004388A0(head, last, key, flag10);
    if (node != last) {
        if (!FUN_00438210(key, reinterpret_cast<const Range*>(node))) {
            r.first = node;
            r.second = false;
            return r;
        }
    }
    r.first = FUN_004406F0(node, key);
    r.second = true;
    return r;
}

// From src/ThirdParty_Fesl/0x00440A60_FUN_00440A60.cpp
// FUNCTION: 0x00440A60
Elem* FUN_00440A60(Elem* src, Elem* srcEnd, Elem* dst)
{
    if (src != srcEnd) {
        int* d = &dst->unk4C;
        int* s = &src->unk4C;
        do {
            if (src != dst)
                dst->FUN_0042A250(src->first, (char*)s[-0x12]);
            ((Owner*)(d - 15))->FUN_0043C190((const Input*)(s - 15));
            *d = *s;
            ((Sub50*)(d + 1))->FUN_0043FD80((Sub50*)(s + 1));
            *((char*)(d + 5)) = *((char*)(s + 5));
            ++dst;
            ++src;
            d += 25;
            s += 25;
        } while (src != srcEnd);
    }
    return dst;
}

// From src/ThirdParty_Fesl/0x00441FE0_FUN_00441FE0.cpp
// FUNCTION: 0x00441FE0
void FUN_00441FE0_Class::FUN_00441FE0() {
    Buffer buffer;
    FeslFields fields;
    fields.FUN_00424460((unsigned char*)&buffer, 128);
    DAT_00C1D9E4->v24()->v7(&fields, 0, 0, 0);
    Method m = &FUN_00441FE0_Class::FUN_00441B90;
    Service* service = DAT_00C1D9E4->v24();
    Request* req = service->v0();
    req->v2(&fields, Callback(this, m), 0, 10000);
    ((FUN_004244C0_Class*)&fields)->Init();
}

// From src/ThirdParty_Fesl/0x00442250_FUN_00442250.cpp
// FUNCTION: 0x00442250
Node** FeslTree::FUN_00442250(Node** out, Key* key) {
    Key* k = (Key* volatile&)key;
    Node* end = &sentinel;
    Node* node = (Node*)sentinel.unk8;
    Node* found = &sentinel;
    while (node) {
        if (!node->key.FUN_004424F0(k)) {
            found = node;
            node = node->right;
        } else {
            node = node->left;
        }
    }
    if (found != end && !k->FUN_004424F0(&found->key))
        *out = found;
    else
        *out = end;
    return out;
}

// From src/ThirdParty_Fesl/0x004424B0_FUN_004424B0.cpp
// FUNCTION: 0x004424B0
FUN_004424B0::FUN_004424B0(int a, int b, int c, int d) {
    unk08 = c;
    unk0C = d;
    unk00 = (int)&DAT_00AE5858;
    unk10 = a;
    unk14 = b;
}

// From src/ThirdParty_Fesl/0x004424F0_FUN_004424F0.cpp
// FUNCTION: 0x004424F0
bool FeslValue::FUN_004424F0(const FeslValue& other) {
    if (unk10 < other.unk10) return 1;
    return unk10 == other.unk10 && unk8 < other.unk8;

}

// From src/ThirdParty_Fesl/0x00442550_FUN_00442550.cpp
// FUNCTION: 0x00442550
Physics::SphereShapePrototype* Physics::SphereShapePrototype::ScalarDelete(unsigned int flags)
{
    this->SphereShapePrototype::~SphereShapePrototype();
    if (flags & 1)
        ::operator delete(this);
    return this;
}

// From src/ThirdParty_Fesl/0x00442770_FUN_00442770.cpp
// FUNCTION: 0x00442770
Unnamed_00442770_entry* Unnamed_00442770::FUN_00442770(const char* name) {
    Unnamed_00442770_entry* result = 0;
    if (!name || !*name) return 0;
    Unnamed_00442770_node* node = head;
    if (node) {
    Unnamed_00442770_node* current = node;
    while (current && !result) {
        Unnamed_00442770_entry* entry = 0;
        if (current) {
            entry = current->unk04();
            current = current->next;
        }
        if (strcmp(entry->unk04(), name) == 0) result = entry;
    }
    }
    return result;
}

// From src/ThirdParty_Fesl/0x004428E0_FUN_004428E0.cpp
// FUNCTION: 0x004428E0
void FeslList::FUN_004428E0() {
    while (unk8 > 0) FUN_004425C0(unk14->f1(), 1);
    unk10 = 0;
    unk8 = 0;
    unk14 = 0;
    unk18 = 0;
    unk1C = 0;
    unkC = 0;
    FUN_00420D60(nested());
}

// From src/ThirdParty_Fesl/0x00442930_FUN_00442930.cpp
// FUNCTION: 0x00442930
void __fastcall FUN_00442930(int* self)
{
    self[2] = 0;
}
