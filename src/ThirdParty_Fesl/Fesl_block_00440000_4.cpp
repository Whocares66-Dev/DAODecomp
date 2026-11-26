#include <intrin.h>
#include "Stub.h"
#include <string.h>
#include <new>

void __fastcall FUN_00443630(void*, __int64, __int64);

struct Elem { int data[8]; };
struct FeslAlloc { void FUN_0041CEC0(void*, int); };
struct FeslVector { Elem* first; Elem* last; Elem* cap; FeslAlloc alloc; void FUN_00438ED0(Elem*, Elem*); };
extern int DAT_00AE8840, DAT_00AE56F8;
char* FUN_0043CBE0(char*, char*, char*);
namespace Fesl { struct FeslDate { char pad[0x40]; char* first; char* last; void FUN_004407C0(); }; }
// Removes inactive 0x88-byte records from the range.

namespace Physics { class MemoryReadStream { public: void vfunction8(const void*); }; }
extern void* DAT_00AE5758;
struct FeslBuffer { char* begin; char* current; char* end; Physics::MemoryReadStream alloc; void FUN_00433270(const char*, const char*); };
struct FeslObject { char data[64]; FeslObject(const FeslObject*); };
struct Vec { int a,b,c; Physics::MemoryReadStream alloc; void FUN_0043FD80(const Vec*); };
struct Entry { FeslBuffer buffer; FeslObject object; Vec vec; char flag; char pad[3]; };
// Copies a range of Fesl records into uninitialized storage.

#pragma pointers_to_members(full_generality, multiple_inheritance)
struct FeslFields { int data[16]; FeslFields(); void Init(); };
struct OnlineFeatures;
typedef void (OnlineFeatures::*Method)(void*, int);
void FUN_00431FA0();
struct Payload { unsigned words[4]; }; struct Callback { void (*fn)(); OnlineFeatures* context; Payload payload; __forceinline Callback(OnlineFeatures* p, Method m) { memset(&payload,0,sizeof(payload)); Payload source; memcpy(&source,&m,sizeof(m)); source.words[2]=payload.words[2]; source.words[3]=payload.words[3]; fn=FUN_00431FA0; context=p; memcpy(&payload,&source,sizeof(payload)); } };
struct Request { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(void*, const Callback&, int); };
struct FUN_00433700_Class { void FUN_00433700(FeslFields*, OnlineFeatures*, Method, int, int); };
struct Service { virtual FUN_00433700_Class* v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(FeslFields*, void*, void*, unsigned); };
struct Manager { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void* v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual Service* v24(); };
namespace Fesl { struct Allocator { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(void*,int); static Allocator* GetInstance(); }; }
extern Manager* DAT_00C1D9E4;
extern int DAT_00BF1690;
struct OnlineFeatures { void FUN_00441FE0(); __declspec(noalias) void FUN_0043C480(void**, unsigned*); void FUN_0043DA00(void*, int); void FUN_00442090(void*, int); };
  struct V2 { virtual void a(); virtual void b(); virtual __int64 c(); };
  struct V1 { virtual void a(); virtual void b(); virtual void c(); virtual void d(); virtual void e(); virtual void f(); virtual void g(); virtual void h(); virtual void i(); virtual void j(); virtual V2* k(); };
struct FUN_004420E0_Class { int pad0[13]; Manager* manager; void FUN_004420E0(); };
// Registers a callback and submits the pending data or falls back to the next request.

struct Node {
    virtual void vf0();
    virtual void* key();
    virtual void vf8();
    virtual void release();
    Node* next;
};
struct FeslList {
    char pad0[5];
    bool compare;
    char pad6[2];
    int count;
    int freeCount;
    char pad10[4];
    Node* head;
    Node* tail;
    Node* freeHead;
    void FUN_004425C0(void* key, bool release);
};
// Removes a matching node from the active list and moves it to the free list.

extern void* __fastcall FUN_00420DC0(int*, void*, unsigned);
extern int DAT_00AE59C0;
extern int DAT_00AE59D0;
struct Node12 { int* vtable; Node12* next; int unk8; };
struct Node36 { int* vtable; Node36* next; int unk8[7]; };
// Allocates a block of nodes and links them into a free list.

extern int DAT_00AE5858;

struct TreePayload {
    int vtable;
    __int64 unk08;
    __int64 unk10;
    TreePayload(const TreePayload& other) throw()
        : vtable((int)&DAT_00AE5858), unk08(other.unk08), unk10(other.unk10) {}
};

struct FeslRBNode {
    FeslRBNode* left;
    FeslRBNode* right;
    FeslRBNode* parent;
    unsigned char color;
    unsigned char pad[3];
    TreePayload payload;
};

struct FeslTreeAllocator {
    void* FUN_0041CE80(unsigned size, int flags);
};

struct FeslTree {
    char pad[0x18];
    FeslTreeAllocator allocator;
    __forceinline FeslRBNode* DoCreateNode(const TreePayload& val) {
        FeslRBNode* node = (FeslRBNode*)allocator.FUN_0041CE80(sizeof(FeslRBNode), 0);
        new (&node->payload) TreePayload(val);
        return node;
    }
    FeslRBNode* FUN_00442E20(FeslRBNode* src, FeslRBNode* parent);
};

// Allocates and clones a single red-black tree node and its payload, attaching it to parent.

struct TreeNode { TreeNode* left; TreeNode* right; TreeNode* parent; int color; unsigned key; };
struct Tree { int unk0; TreeNode* head; TreeNode* first; TreeNode* root; int unk10; int count; struct Allocator { void* FUN_0041CE80(unsigned, int); } allocator; };
struct Result { TreeNode* node; bool inserted; };
TreeNode* FUN_00421120(TreeNode*);
void FUN_00421200(TreeNode*, TreeNode*, void*, int);
// Inserts a key into an ordered tree if it is absent.

struct FUN_00443200 {
    __int64 GetValue() const;
};

namespace FESL {
void FUN_00443210();
struct Object {
    Object* Destroy(unsigned char flags);
};
void Free(void* p, int size);
}

// Runs FUN_00443210, then frees this allocation when flags bit 0 is set.

struct Packet {
    int pad0[4];
    __int64 size;
};
void __stdcall FUN_004432C0(Packet* packet, int unused);
// Forwards packets whose size is at least 65536.

typedef struct { int pad[3]; void* value; void FUN_00442330(void* value); } Unnamed;
void __fastcall FUN_00425580(unsigned char* self);

// Calls the virtual accessor, processes its field, and resets the returned object.

// From src/ThirdParty_Fesl/0x004407C0_FUN_004407C0.cpp
// FUNCTION: 0x004407C0
void Fesl::FeslDate::FUN_004407C0() {
    char* p = first;
    while (p != last) {
        if (!p[0x84]) {
            char* next = p + 0x88;
            if (next < last) FUN_0043CBE0(next,last,p);
            last -= 0x88;
            char* q = last;
            *(int**)(q+0x78) = &DAT_00AE8840; _ReadWriteBarrier();
            *(int**)(q+0x10) = &DAT_00AE56F8;
            FeslVector* v = (FeslVector*)(q+0x14);
            v->FUN_00438ED0(v->first,v->last);
            if (v->first) v->alloc.FUN_0041CEC0(v->first, (v->cap-v->first)*32);
            char* s = *(char**)q;
            int n = *(char**)(q+8)-s;
            if (n>1 && s) ((FeslAlloc*)(q+12))->FUN_0041CEC0(s,n);
        } else p += 0x88;
    }
}

// From src/ThirdParty_Fesl/0x004409A0_FUN_004409A0.cpp
// FUNCTION: 0x004409A0
void FUN_004409A0(Entry** out, Entry* first, Entry* last, Entry* dest) {
 *out = dest;
 if (first != last) {
 char* cursor = (char*)first + 0x4c;
 do {
  Entry* p = *out;
  if (p) {
   p->buffer.begin = 0; p->buffer.current = 0; p->buffer.end = 0;
   p->buffer.alloc.vfunction8((cursor - 0x40));
   p->buffer.FUN_00433270(first->buffer.begin, *(char**)(cursor - 0x48));
   p->object.FeslObject::FeslObject((FeslObject*)(cursor - 0x3c));
   FeslObject* obj = &p->object;
   Vec* v = (Vec*)((char*)obj + 64);
   *(void**)obj = &DAT_00AE5758;
   v->a = 0; v->b = 0; v->c = 0;
   v->alloc.vfunction8("EASTL vector");
   ((Stub*)&v->alloc)->NoOp_4("EASTL vector_map");
   *(int*)((char*)obj + 60) = *(int*)((char*)(FeslObject*)(cursor - 0x3c) + 60);
   v->FUN_0043FD80((Vec*)(cursor + 4));
   char c = *(cursor + 0x14); first = (Entry* volatile&)first; *(char*)((char*)v + 16) = c;
  }
  ++*out; ++first; cursor += 100;
 } while (first != last);
 }
}

// From src/ThirdParty_Fesl/0x004420E0_FUN_004420E0.cpp
// FUNCTION: 0x004420E0
void FUN_004420E0_Class::FUN_004420E0() {

 OnlineFeatures* self;
 {
 Method m=&OnlineFeatures::FUN_0043DA00; Request* request=(Request*)manager->v24()->v0();
 self=(OnlineFeatures*)((char*)this-8);
 request->v6(&DAT_00BF1690, Callback(self, m), 0);
 void* data; unsigned size=0;
 self->FUN_0043C480(&data,&size);
 unsigned length=size;
 if (length>0)
 {
  FeslFields fields;
  struct { __int64 value; int valid; } key = {0,0};
  key.value=((V1*)DAT_00C1D9E4->v18())->k()->c(); key.valid=1;
  Service* service=DAT_00C1D9E4->v24();
  service->v12(&fields,&key,data,length);
  DAT_00C1D9E4->v24()->v0()->FUN_00433700(&fields,self,&OnlineFeatures::FUN_00442090,0,10000);
  Fesl::Allocator::GetInstance()->v8(data,2);
  fields.Init();
  return;
 }
 }
 self->FUN_00441FE0();
}

// From src/ThirdParty_Fesl/0x004425C0_FUN_004425C0.cpp
// FUNCTION: 0x004425C0
void FeslList::FUN_004425C0(void* key, bool release) {
    Node* previous = 0;
    Node* node = head;
    while (node) {
        if (!compare && node->key() != key) {
        } else if (!compare || memcmp(node->key(), key, 4) == 0) break;
        previous = node;
        node = node->next;
    }
    if (node) {
        if (release) node->release();
        if (previous) previous->next = node->next;
        else head = node->next;
        if (tail == node) tail = previous;
        node->next = freeHead;
        --count;
        ++freeCount;
        freeHead = node;
    }
}

// From src/ThirdParty_Fesl/0x00442B40_FUN_00442B40.cpp
// FUNCTION: 0x00442B40
void __fastcall FUN_00442B40(char* self, void* unused, unsigned count) {
    if (self[4]) {
        unsigned size = count * 12;
        Node12* base = (Node12*)FUN_00420DC0((int*)(self + 0x20), unused, size);
        Node12* p;
        unsigned i = count - 1;
        if (i > 0) {
          p = base;
          do {
            if (p) p->vtable = &DAT_00AE59C0;
            p->next = p + 1;

            ++p;
          } while (--i);
        }
        p = (Node12*)((char*)&base[count - 1]);
        if (p) p->vtable = &DAT_00AE59C0;
        ((Node12*)((char*)&base[count - 1]))->next = 0;
    } else {
        unsigned size = count * 36;
        Node36* base = (Node36*)FUN_00420DC0((int*)(self + 0x20), unused, size);
        Node36* p;
        unsigned i = count - 1;
        if (i > 0) {
          p = base;
          do {
            if (p) p->vtable = &DAT_00AE59D0;
            p->next = p + 1;

            ++p;
          } while (--i);
        }
        p = (Node36*)((char*)&base[count - 1]);
        if (p) p->vtable = &DAT_00AE59D0;
        ((Node36*)((char*)&base[count - 1]))->next = 0;
    }
}

// From src/ThirdParty_Fesl/0x00442E20_FUN_00442E20.cpp
// FUNCTION: 0x00442E20
FeslRBNode* FeslTree::FUN_00442E20(FeslRBNode* src, FeslRBNode* parent) {
    FeslRBNode* node = DoCreateNode(src->payload);
    node->left = 0;
    node->right = 0;
    node->parent = parent;
    node->color = src->color;
    return node;
}

// From src/ThirdParty_Fesl/0x00442F90_FUN_00442F90.cpp
// FUNCTION: 0x00442F90
void __fastcall FUN_00442F90(Tree* self, void*, Result* out, unsigned* key, int unused) {
 TreeNode* parent = (TreeNode*)&self->head;
 TreeNode* node = self->root;
 bool less = true;
 while (node) { parent = node; less = *key < node->key; node = less ? node->right : node->left; }
 TreeNode* insertionParent = parent;
 if (less) {
  if (parent != self->first) { parent = FUN_00421120(parent); } else {
   int side = parent != (TreeNode*)&self->head && *key >= parent->key;
   TreeNode* n = (TreeNode*)self->allocator.FUN_0041CE80(20, 0);
   if (&n->key) n->key = *key;
   FUN_00421200(n, parent, &self->head, side);
   ++self->count; out->node = n; out->inserted = true; return;
  }
 }
 if (parent->key < *key) {
  int side = insertionParent != (TreeNode*)&self->head && *key >= insertionParent->key;
  TreeNode* n = (TreeNode*)self->allocator.FUN_0041CE80(20, 0);
  if (&n->key) n->key = *key;
  FUN_00421200(n, insertionParent, &self->head, side);
  ++self->count; out->node = n; out->inserted = true; return;
 }
 out->node = parent; out->inserted = false;
}

// From src/ThirdParty_Fesl/0x00443200_FUN_00443200.cpp
// FUNCTION: 0x00443200
__int64 FUN_00443200::GetValue() const
{
    return *reinterpret_cast<const __int64*>(reinterpret_cast<const char*>(this) + 0xb8);
}

// From src/ThirdParty_Fesl/0x00443580_FUN_00443580.cpp
// FUNCTION: 0x00443580
FESL::Object* FESL::Object::Destroy(unsigned char flags)
{
    FUN_00443210();
    if ((flags & 1) != 0)
        FESL::Free(this, 0x130);
    return this;
}

// From src/ThirdParty_Fesl/0x00443790_FUN_00443790.cpp
// FUNCTION: 0x00443790
void __stdcall FUN_00443790(Packet* packet, int unused) {
    if (packet->size >= 65536)
        FUN_004432C0(packet, unused);
}

// From src/ThirdParty_Fesl/0x004437C0_FUN_004437C0.cpp
// FUNCTION: 0x004437C0
void __fastcall FUN_004437C0(void* context, __int64 a, __int64 b)
{
    FUN_00443630(context, a, b);
    _ReadWriteBarrier();
}

// From src/ThirdParty_Fesl/0x00443A90_FUN_00443A90.cpp
// FUNCTION: 0x00443A90
void __fastcall FUN_00443A90(void* self)
{
    typedef unsigned char* (__thiscall *Accessor)(void*);
    unsigned char* object = (*(Accessor**)self)[1](self);
    Unnamed* field = (Unnamed*)(object + 0xe0);
    field->FUN_00442330(field->value);
    FUN_00425580(object);
}
