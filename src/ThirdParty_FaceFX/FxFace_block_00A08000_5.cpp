#include <stddef.h>
#include "OC3Ent/Face/FxString.h"  // verified class header (tools/adopt.py)

int DAT_00C4BD44;
int FUN_00A0B410();
void __fastcall FUN_00A0DB80(int self);

namespace OC3Ent { namespace Face {

void* __cdecl FxAlloc(unsigned size);
void __cdecl FxFree(void* p, unsigned size);

class FxObject {
public:
    virtual ~FxObject();
    __forceinline static void* operator new(size_t size) { return FxAlloc(size); }
    __forceinline static void operator delete(void* p, size_t size) { FxFree(p, size); }
};

class FxRefObject : public FxObject {
public:
    unsigned refs;
};



class FxRefString : public FxRefObject {
public:
    FxString unk08;
    FxRefString(const char*);
};

} }

struct FxListNode {
    OC3Ent::Face::FxRefString* value;
    FxListNode* next;
    FxListNode* prev;
};

struct FxList {
    FxListNode* head;
    unsigned count;

    __forceinline void InitHead() {
        FxListNode* node = static_cast<FxListNode*>(OC3Ent::Face::FxAlloc(sizeof(FxListNode)));
        head = node;
        if (node) {
            node->next = 0;
            node->prev = 0;
        }
        head->next = head;
        head->prev = head;
    }

    __forceinline FxListNode* End() {
        if (!head)
            InitHead();
        return head;
    }

    __forceinline FxListNode* Insert(FxListNode* pos, OC3Ent::Face::FxRefString* value) {
        FxListNode* node = static_cast<FxListNode*>(OC3Ent::Face::FxAlloc(sizeof(FxListNode)));
        FxListNode* prev = pos->prev;
        if (node) {
            node->value = value;
            node->next = pos;
            node->prev = prev;
        }
        node->prev->next = node;
        node->next->prev = node;
        ++count;
        return node;
    }
};

extern FxList* DAT_00C3FD28;

class FxTable {
public:
    bool FUN_00A09250(const char*, unsigned*);
    __declspec(noalias) bool FUN_00A09060(const char*, unsigned*);
};

extern FxTable DAT_00C3FD30;

namespace OC3Ent { namespace Face {
struct FxName {
    FxListNode* entry;
    void FUN_00A09490(const char*);
};
} }

// Replaces separators and quotes, interns the resulting name and retains its string.

namespace OC3Ent { namespace Face { void FxFree(void*, unsigned); } }
struct Entry { void* data; unsigned capacity; unsigned size; unsigned unkC; };
struct Bucket { Entry* volatile data; volatile unsigned capacity; volatile unsigned size; };
struct FxState { unsigned unk0, unk4, unk8, unkC; Bucket buckets[4096]; };
// Releases each bucket and clears the state.

namespace OC3Ent { namespace Face {
struct FxAnimGroup { int pad0[5]; FxAnimGroup* next; int pad18; ~FxAnimGroup(); };
void FxFree(void*, int);
}}
// Frees the linked animation groups and their sentinel.

namespace OC3Ent { namespace Face { void FxFree(void*, int); } }
struct List;
extern List* DAT_00C4BD40;
struct Node { int unk0; Node* next; };
struct List {
    Node* head; int tail;
    void FUN_00A0A5A0();
    __forceinline void Destroy() {
        if (this) {
            FUN_00A0A5A0();
            if (head) {
                OC3Ent::Face::FxFree(head, 12);
                head = 0;
            }
        }
        OC3Ent::Face::FxFree(DAT_00C4BD40, 8);
        DAT_00C4BD40 = 0;
    }
};
void FUN_00A0A7A0();
// Frees the FaceFX list and its allocated head.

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
OC3Ent::Face::FxObject* __cdecl Stub_ReturnZero();
// Creates class metadata for FxActorInstance (base FxNamedObject).

// From src/ThirdParty_FaceFX/0x00A09490_FUN_00A09490.cpp
// FUNCTION: 0x00A09490
void OC3Ent::Face::FxName::FUN_00A09490(const char* text) {
    char buffer[512];
    unsigned end = 0, i = 0;
    const char* src = text;
    char* dst = buffer;
    do {
        if (!*src) {
            end = i;
            break;
        }
        if (*src == '|')
            *dst = '_';
        else if (*src == '"')
            *dst = '\'';
        else
            *dst = *src;
        ++i;
        ++src;
        ++dst;
    } while (i < sizeof(buffer));

    buffer[end] = 0;
    unsigned found = 0;
    const unsigned char success = DAT_00C3FD30.FUN_00A09060(buffer, &found);
    if (success != 0U && found) {
        entry = reinterpret_cast<FxListNode*>(found);
    } else {
        FxRefString* value = new FxRefString(buffer);
        FxListNode* node = DAT_00C3FD28->Insert(DAT_00C3FD28->End(), value);
        entry = node;
        DAT_00C3FD30.FUN_00A09250(buffer, reinterpret_cast<unsigned*>(this));
    }
    ++entry->value->refs;
}

// From src/ThirdParty_FaceFX/0x00A09850_FUN_00A09850.cpp
// FUNCTION: 0x00A09850
void __fastcall FUN_00A09850(FxState* state) {
    volatile unsigned* size = &state->buckets[0].size;
    int i = 4096;
    do {
        Entry* data = ((Bucket*)(size - 2))->data;
        ((Bucket*)(size - 2))->data = 0;
        unsigned capacity = ((Bucket*)(size - 2))->capacity;
        ((Bucket*)(size - 2))->capacity = 0;
        unsigned count = *size;
        *size = 0;
        Entry* end = data + count;
        for (Entry* p = data; p != end; ++p) {
            if (p) {
                OC3Ent::Face::FxFree(p->data, p->capacity);
                p->data = 0;
                p->size = 0;
                p->capacity = 0;
            }
        }
        OC3Ent::Face::FxFree(data, capacity * 16);
            size += 3; } while (--i);
    state->unk0 = 0; state->unk4 = 0; state->unk8 = 0; state->unkC = 0;
}

// From src/ThirdParty_FaceFX/0x00A0A8D0_FUN_00A0A8D0.cpp
// FUNCTION: 0x00A0A8D0
void __fastcall FUN_00A0A8D0(OC3Ent::Face::FxAnimGroup** head)
{
    OC3Ent::Face::FxAnimGroup* first = *head;
    if (first) {
        OC3Ent::Face::FxAnimGroup* current = first->next;
        while (current != *head) {
            OC3Ent::Face::FxAnimGroup* old = current;
            current = current->next;
            old->~FxAnimGroup();
            OC3Ent::Face::FxFree(old, 0x1c);

        }
        if (*head) (*head)->~FxAnimGroup();
        OC3Ent::Face::FxFree(*head, 0x1c);
        *head = 0;
        head[1] = 0;
    }
}

// From src/ThirdParty_FaceFX/0x00A0B4D0_FUN_00A0B4D0.cpp
// FUNCTION: 0x00A0B4D0
void FUN_00A0B4D0() {
    FUN_00A0A7A0();
    DAT_00C4BD40->Destroy();
}

// From src/ThirdParty_FaceFX/0x00A0B540_FUN_00A0B540.cpp
// FUNCTION: 0x00A0B540
void FUN_00A0B540()
{
  int v = DAT_00C4BD44;
  if (v == 0) {
    v = FUN_00A0B410();
    DAT_00C4BD44 = v;
  }
  FUN_00A0DB80(v);
}

// From src/ThirdParty_FaceFX/0x00A0B8A0_FUN_00A0B8A0.cpp
// FUNCTION: 0x00A0B8A0
OC3Ent::Face::FxClass* fun_00A0B8A0() {
 return new OC3Ent::Face::FxClass("FxActorInstance", 0, (int)(DAT_00C4BDA4 ? DAT_00C4BDA4 : (DAT_00C4BDA4 = fun_00A12DC0())), 0x48, Stub_ReturnZero);
}
