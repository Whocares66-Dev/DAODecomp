#include <string.h>
#include <intrin.h>
#include "Stub.h"
#include <new>

extern volatile int DAT_00C4BD44;
int FUN_00A0B410();

bool __cdecl FUN_00A08DE0(unsigned int*, const char*);
struct Entry { unsigned int words[4]; };
struct Bucket { Entry* data; int unk4; unsigned int count; void FUN_00A09160(int); };
struct FxTable { int unk0; int unk4; int unk8; int unkC; Bucket buckets[4096]; bool FUN_00A09390(const char*); };
// Removes a matching string from its hash bucket.

namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned int);
struct FxName { void FUN_00A09900(const char*); static FxName NullName; };
extern void* DAT_00C3FD28;
extern FxName DAT_00C4BD5C;
extern FxName DAT_00C4BD48;
}}

// best attempt, score 0 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x00AC8128 and 0x00BE3A2C have blank library names, but compiler-generated EH handler and funcinfo have nonempty names. Score 8, zero bytes differ. Linkage, qualifiers, parameter types and renaming tested; arbitrary rename hides the checker errors but is unsupported by naming evidence. Suspect checker mishandles unnamed compiler-generated EH references.
namespace OC3Ent { namespace Face {
struct FxAnimGroup {
    int unk0, unk4, unk8, unkC, unk10;
    FxAnimGroup(const FxAnimGroup&);
    ~FxAnimGroup();
};
struct FxAnimGroupNode {
    FxAnimGroup group;
    FxAnimGroupNode* unk14;
    FxAnimGroupNode* unk18;
    FxAnimGroupNode(const FxAnimGroup& g, FxAnimGroupNode* p, FxAnimGroupNode* q) : group(g), unk14(p), unk18(q) {}
};
void* __cdecl FxAlloc(unsigned int);
}}
void __cdecl FxFace_CopyAnimGroup(OC3Ent::Face::FxAnimGroup*, OC3Ent::Face::FxAnimGroup*);
// Inserts a copied animation group into a linked list.

namespace OC3Ent { namespace Face { void* __cdecl FxAlloc(unsigned); void __cdecl FxFree(void*, unsigned); } }
struct Item { virtual Stub* Get(); virtual void unk04(); virtual void Destroy(int); };
struct Node { Item* item; Node* next; Node* prev; };
struct List { Node* head; int tail; };
extern List* DAT_00C4BD40;
extern unsigned char DAT_00C1B9C8;
void __fastcall FUN_00A0A5A0(List*);
__forceinline Node* Head(List* list) {
    if (!list->head) {
        Node* p = (Node*)OC3Ent::Face::FxAlloc(12);
        list->head = p;
        if (p) { p->next = 0; p->prev = 0; }
        list->head->next = list->head;
        list->head->prev = list->head;
    }
    return list->head;
}
// Destroys the list's objects and clears the list.

namespace OC3Ent { namespace Face {
class FxActor {
public:
    ~FxActor();
    FxActor* vfunction3(unsigned char flags);
};
void FxFree(void* p, int size);
}}

namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned int);
class FxObject;
class FxClass {
public:
 int unk0[6];
 static void* operator new(unsigned int n) { return FxAlloc(n); }
 static void operator delete(void*, unsigned int);
 FxClass(const char*, FxClass*, int, int, FxObject* (__cdecl*)());
};
} }
extern OC3Ent::Face::FxClass* DAT_00C4BDA4;
OC3Ent::Face::FxClass* fun_00A12DC0();
OC3Ent::Face::FxObject* __cdecl FUN_00A0B680();
// Creates class metadata for FxAnimSet.

extern void* volatile DAT_00C4BD4C;
void* FUN_00A0B6F0();
class FxAnimSet { public: static void vfunction1(); };

namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned);
void __cdecl FxFree(void*, unsigned);
} }
struct Element { int data[12]; };
template<class T> __forceinline void construct(T* dest, const T& source) { new (dest) T(source); }
template<class T> __forceinline void swapValues(T& a, T& b) { T t = a; a = b; b = t; }
struct Storage {
    Element* data;
    unsigned capacity, size;
    __forceinline Storage(unsigned oldCapacity) {
        if (!oldCapacity) capacity = 1;
        else {
            capacity = oldCapacity * 2;
            if (!capacity) { data = 0; size = 0; return; }
        }
        data = (Element*)OC3Ent::Face::FxAlloc(capacity * sizeof(Element));
        size = 0;
    }
    __forceinline ~Storage() { OC3Ent::Face::FxFree(data, capacity * sizeof(Element)); }
    __forceinline void Swap(Storage& other) {
        swapValues(data, other.data);
        swapValues(capacity, other.capacity);
        swapValues(size, other.size);
    }
    void FUN_00A0BED0(const Element& item);
};
// Appends a 48-byte element, growing the backing array when needed.

namespace OC3Ent { namespace Face { void FxFree(void*, int); } }
struct Buffer { void* data; int count; int unk8; };
// Clears a FaceFX buffer and frees its counted allocation.

// From src/ThirdParty_FaceFX/0x00A09390_FUN_00A09390.cpp
// FUNCTION: 0x00A09390
bool FxTable::FUN_00A09390(const char* text) {
 unsigned int hash = 0x1505;
 unsigned int len = strlen(text);
 for (unsigned int i = 0; i < len; ++i) hash = hash * 33 + text[i];
 Bucket* b = &buckets[hash & 0xfff];
 Entry* p = b->data;
 Entry* end = p + b->count;
 while (p != end) {
  if (FUN_00A08DE0(p->words, text)) { ++unk4; b->FUN_00A09160(p - b->data); return true; }
  ++p;
 }
 return false;
}

// From src/ThirdParty_FaceFX/0x00A09B50_FUN_00A09B50.cpp
// FUNCTION: 0x00A09B50
void FUN_00A09B50() {
    if (!OC3Ent::Face::DAT_00C3FD28) {
        void* p = OC3Ent::Face::FxAlloc(8);
        OC3Ent::Face::DAT_00C3FD28 = p;
        if (p) {
            ((int*)p)[0] = 0;
            ((int*)p)[1] = 0;
        }
        OC3Ent::Face::FxName::NullName.FUN_00A09900("");
        OC3Ent::Face::DAT_00C4BD5C.FUN_00A09900("Default");
        OC3Ent::Face::DAT_00C4BD48.FUN_00A09900("NewActor");
    }
}

// From src/ThirdParty_FaceFX/0x00A0A4F0_FUN_00A0A4F0.cpp
// FUNCTION: 0x00A0A4F0
OC3Ent::Face::FxAnimGroupNode** __fastcall FxFace_InsertAnimationGroup(int* list, void*, OC3Ent::Face::FxAnimGroupNode** out, const OC3Ent::Face::FxAnimGroup& group, OC3Ent::Face::FxAnimGroupNode* pos)
{
    using namespace OC3Ent::Face;
    FxAnimGroupNode* node = (FxAnimGroupNode*)FxAlloc(0x1c);
    FxAnimGroupNode* prev = pos->unk18;
    {
        FxAnimGroupNode temp(group, pos, prev);
        FxFace_CopyAnimGroup(&node->group, &temp.group);
    }
    node->unk18->unk14 = node;
    node->unk14->unk18 = node;
    _ReadWriteBarrier();
    ++list[1];
    *out = node;
    return out;
}

// From src/ThirdParty_FaceFX/0x00A0A7A0_FUN_00A0A7A0.cpp
// FUNCTION: 0x00A0A7A0
void FUN_00A0A7A0() {
    if (DAT_00C4BD40) {
        if (DAT_00C1B9C8) {
            Node* node = Head(DAT_00C4BD40)->next;
            Node* end = Head(DAT_00C4BD40);
            while (node != end) {
                Item* item = node->item;
                int size = item->Get()->GetDword_0x10();
                item->Destroy(0);
                OC3Ent::Face::FxFree(item, size);
                node = node->next;
            }
        }
        FUN_00A0A5A0(DAT_00C4BD40);
    }
}

// From src/ThirdParty_FaceFX/0x00A0B4A0_FUN_00A0B4A0.cpp
// FUNCTION: 0x00A0B4A0
OC3Ent::Face::FxActor* OC3Ent::Face::FxActor::vfunction3(unsigned char flags)
{
    this->~FxActor();
    if ((flags & 1) != 0)
        OC3Ent::Face::FxFree(this, 0x60a4);
    return this;
}

// From src/ThirdParty_FaceFX/0x00A0B520_FUN_00A0B520.cpp
// FUNCTION: 0x00A0B520
void FUN_00A0B520()
{
    if (DAT_00C4BD44 == 0) {
        DAT_00C4BD44 = FUN_00A0B410();
    }
}

// From src/ThirdParty_FaceFX/0x00A0B6F0_FUN_00A0B6F0.cpp
// FUNCTION: 0x00A0B6F0
OC3Ent::Face::FxClass* fun_00A0B6F0() {
 return new OC3Ent::Face::FxClass("FxAnimSet", 0, (int)(DAT_00C4BDA4 ? DAT_00C4BDA4 : (DAT_00C4BDA4 = fun_00A12DC0())), 0x20, FUN_00A0B680);
}

// From src/ThirdParty_FaceFX/0x00A0B7A0_FUN_00A0B7A0.cpp
// FUNCTION: 0x00A0B7A0
void FxAnimSet::vfunction1() {
    if (DAT_00C4BD4C == 0) DAT_00C4BD4C = FUN_00A0B6F0();
}

// From src/ThirdParty_FaceFX/0x00A0B7E0_FUN_00A0B7E0.cpp
// FUNCTION: 0x00A0B7E0
int FUN_00A0B7E0(unsigned int param_1)
{
    int result = 3;
    switch (param_1) {
    case 0:
    case 3:
        return 0;
    case 1:
    case 4:
        return 1;
    case 2:
    case 5:
        result = 2;
        break;
    case 6:
        return 3;
    }
    return result;
}

// From src/ThirdParty_FaceFX/0x00A0BED0_FUN_00A0BED0.cpp
// FUNCTION: 0x00A0BED0
void Storage::FUN_00A0BED0(const Element& item) {
    if (size >= capacity) {
        Storage temp(capacity);
        for (; temp.size < size; ++temp.size) {
            construct(temp.data + temp.size, data[temp.size]);
        }
        new (temp.data + temp.size) Element(item);
        ++temp.size;
        Swap(temp);
    } else {
        new (data + size) Element(item);
        ++size;
    }
}

// From src/ThirdParty_FaceFX/0x00A0BF90_FUN_00A0BF90.cpp
// FUNCTION: 0x00A0BF90
void __fastcall FUN_00A0BF90(Buffer* self) {
    OC3Ent::Face::FxFree(self->data, self->count * 0x30);
    self->data = 0;
    self->unk8 = 0;
    self->count = 0;
}
