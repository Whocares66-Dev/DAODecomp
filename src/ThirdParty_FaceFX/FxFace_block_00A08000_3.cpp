#include "OC3Ent/Face/FxString.h"  // verified class header (tools/adopt.py)
#include <string.h>

struct Node { int key; Node* next; Node* prev; };
struct Iter { Node* p; Iter(Node* x):p(x) {} Iter(const Iter& x):p(x.p) {} };
namespace OC3Ent { namespace Face { void __cdecl FxFree(void*, unsigned int); } }
struct FUN_00A08C30_this { Node* head; int count; void Remove(int* key); };
// Removes entries matching key from a circular list and frees each removed node.

namespace OC3Ent { namespace Face {
struct FxNameEntry { int unk0; int unk4; FxString string; };
struct FxName { FxNameEntry* entry; static FxName* NullName; };
void* __cdecl FxAlloc(unsigned int);
void __cdecl FxFree(void*, unsigned int);
}}
// Gets or initializes the FxName entry and ensures its string buffer is allocated.

// best attempt, score 8 (0 = match), sol, from a run that did not finish (no-result: rate limited: codex usage limit: {"type":"turn.failed","error":{"message":"You’ve hit your usage limit. Visit https://ch)
namespace OC3Ent { namespace Face {
void __cdecl FxFree(void*, unsigned);

}}
struct FaceText { char* data; unsigned capacity, length; FaceText& FUN_00A08C90(const FaceText&); FaceText(const OC3Ent::Face::FxString& s) { FUN_00A08C90(*(const FaceText*)&s); } ~FaceText() { OC3Ent::Face::FxFree(data, capacity); } };
struct Entry { FaceText text; unsigned value; Entry(const OC3Ent::Face::FxString& s, unsigned* v) : text(s), value(*v) {} };
struct Bucket { Entry* data; unsigned capacity, count; void FUN_00A15D40(const Entry&); };
struct FxTable { unsigned count, unk4, collisions, hits; Bucket buckets[4096]; bool FUN_00A09250(const char*, unsigned*); };
bool __cdecl FUN_00A08DE0(unsigned*, const char*);
// Inserts a string and value into a hash bucket when the string is absent.

struct Outer {
    virtual void f0();
    virtual void f1();
    virtual ~Outer();
    int unk4, unk8, unkC, unk10;
    Outer* FUN_00A0D980(Outer*);
};
struct Array {
    Outer* unk0;
    int unk4;
    unsigned unk8;
    void FUN_00A0A120(unsigned);
};
// Removes an element, shifting subsequent values and clearing the last slot.

// best attempt, score 0 (0 = match), GPT-6.1 Terra (Codex): Score 8, zero bytes differ. Placement delete declaration generates EH frame and moving placement construction before conditional matches all instructions. Checker misidentifies compiler-generated EH symbols as FUN_00A0A1A0 address references and rejects their unnamed addresses; renaming the function avoids the checker bug but would invent a name. Best file may have an invented name from the diagnostic check.
inline void* operator new(unsigned int, void* p) { return p; }
void operator delete(void*, void*) throw();
namespace OC3Ent { namespace Face {
class FxAnimGroup {
public:
    int unk0, unk4, unk8, unkC, unk10;
    int unk14;
    int unk18;
    FxAnimGroup(FxAnimGroup* source);
};
}}

extern int* DAT_00C4BD40;
namespace OC3Ent { namespace Face { void* __cdecl FxAlloc(unsigned int); } }

namespace OC3Ent { namespace Face {
void FxFree(void* p, unsigned int size);
} }

struct FxElem {
    virtual void v0();
    virtual void v1();
    virtual ~FxElem();
    int a, b, c, d;
};

struct FxElemArray {
    FxElem* data;
    unsigned int capacity;
    unsigned int count;
};

// Destroys every 20-byte element of the array, frees the storage and resets it.

namespace OC3Ent { namespace Face {
void * __cdecl FxAlloc(unsigned int);
} }

struct FxListNode {
    int value;
    FxListNode* next;
    FxListNode* prev;
};

struct FxList {
    FxListNode* head;

    __forceinline FxListNode* Head() {
        if (head == 0) {
            FxListNode* n = (FxListNode*)OC3Ent::Face::FxAlloc(sizeof(FxListNode));
            head = n;
            if (n) {
                n->next = 0;
                n->prev = 0;
            }
            head->next = head;
            head->prev = head;
        }
        return head;
    }

    // Finds the first node whose value equals *val; *it is the result.
    FxListNode** FUN_00A0A2A0(FxListNode** __restrict it, const int* val);
};

namespace OC3Ent { namespace Face { void* __cdecl FxAlloc(unsigned int); } }
struct FxArray { char data[16]; void FUN_00A19360(void*, void*); };
struct FxData { char data[32]; void FUN_00A1BE80(void*); };
struct FxNode;
struct FxObject { char pad[12]; FxArray array; char pad1[32]; FxData data; char pad2[0x6024]; FxNode* head; void FUN_00A0A600(); };
struct FxItem { void FUN_00A0C5E0(FxObject*); };
struct FxNode { FxItem* item; FxNode* next; FxNode* prev; };
// Updates the arrays and visits each linked item.

void __fastcall FUN_00A0A5A0(void*);
namespace OC3Ent { namespace Face { void FxFree(void*, int); } }
// Clears the owned FaceFX allocation after running the object's cleanup routine.

struct FaceNode { int unk0; FaceNode* prev; FaceNode* next; };
struct FaceList { FaceNode* head; int count; void Remove(FaceNode* node); };
namespace OC3Ent { namespace Face { void FxFree(void* p, int size); }}
// Unlinks a node from a circular list and frees its 12-byte allocation.

namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned int);
class FxObject;
class FxClass {
public:
 int unk0[6];
 static void* operator new(unsigned int n) { return FxAlloc(n); }
 static void operator delete(void*, unsigned int);
 FxClass(const char*, int, FxClass*, int, FxObject* (__cdecl*)());
};
} }
extern OC3Ent::Face::FxClass* DAT_00C4BDA4;
OC3Ent::Face::FxClass* FUN_00A12DC0();
OC3Ent::Face::FxObject* __cdecl FUN_00A0B3A0();
// Creates class metadata for FxActor.

// From src/ThirdParty_FaceFX/0x00A09250_FUN_00A09250.cpp
// FUNCTION: 0x00A09250
bool FxTable::FUN_00A09250(const char* text, unsigned* value) {
 unsigned hash = 0x1505;
 unsigned len = strlen(text);
 for (unsigned i = 0; i < len; ++i) hash = hash * 33 + text[i];
 Bucket* b = &buckets[hash & 0xfff];
 Entry* p = b->data;
 Entry* end = p + b->count;
 for (;;) {
  if (p == end) break;
  if (FUN_00A08DE0((unsigned*)&p->text, text)) { ++hits; return 0; }
  ++p;
 }
 if (b->count) ++collisions;
 ++count;
 OC3Ent::Face::FxString str(text, 0xffffffff);
 Entry entry(str, value);
 b->FUN_00A15D40(entry);
 return 1;
}

// From src/ThirdParty_FaceFX/0x00A0A600_FUN_00A0A600.cpp
// FUNCTION: 0x00A0A600
void FxObject::FUN_00A0A600() {
 data.FUN_00A1BE80(&array + 1);
 array.FUN_00A19360(&array + 1, &data);
 if (!head) {
  FxNode* p = (FxNode*)OC3Ent::Face::FxAlloc(12);
  head = p;
  if (p) { p->next = 0; p->prev = 0; }
  head->next = head; head->prev = head;
 }
 FxNode* node = head->next;
 if (!head) {
  FxNode* p = (FxNode*)OC3Ent::Face::FxAlloc(12);
  head = p;
  if (p) { p->next = 0; p->prev = 0; }
  head->next = head; head->prev = head;
 }
 FxNode* end = head;
 while (node != end) { node->item->FUN_00A0C5E0(this); node = node->next; }
}
