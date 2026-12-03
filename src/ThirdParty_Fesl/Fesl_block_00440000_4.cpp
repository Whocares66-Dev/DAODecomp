// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "ServiceHubImpl.h"
#include <intrin.h>
#include "Stub.h"
#include <string.h>
#include <new>
#include "Fesl/AllocatorImpl.h"
#include "Fesl/TxnPacket.h"

struct Elem
{
    int data[8];
};
struct FeslAlloc
{
    void FUN_0041CEC0(void *, int);
};
struct FeslVector
{
    Elem *first;
    Elem *last;
    Elem *cap;
    FeslAlloc alloc;
    void FUN_00438ED0(Elem *, Elem *);
};
extern int DAT_00AE8840, DAT_00AE56F8;
char *FUN_0043CBE0(char *, char *, char *);
// A 0x88-byte achievement record: its key string, then the mapped value whose
// table pointer is at +0x10, string vector at +0x14 and date at +0x78.
struct Fesl4404Record
{
    char *text;
    char *textEnd;
    char *textCapacity;
    FeslAlloc textAlloc;
    int *vtable;
    FeslVector values;
    char pad24[0x54];
    int *dateVtable;
    char pad7C[8];
    char active;
};
struct Fesl4404RecordVector
{
    char pad[0x40];
    Fesl4404Record *first;
    Fesl4404Record *last;
    void FUN_004407C0();
};
// Removes inactive 0x88-byte records from the range.

namespace Physics
{
class Fesl4404MemoryReadStream
{
  public:
    void vfunction8(const void *);
};
} // namespace Physics
extern void *DAT_00AE5758;
struct FeslBuffer
{
    char *begin;
    char *current;
    char *end;
    Physics::Fesl4404MemoryReadStream alloc;
    void FUN_00433270(const char *, const char *);
};
struct FeslObject
{
    void *vtable;
    char data[56];
    int unk3C;
    FeslObject(const FeslObject *);
};
struct Vec
{
    int a, b, c;
    Physics::Fesl4404MemoryReadStream alloc;
    void FUN_0043FD80(const Vec *);
};
struct Fesl4404Values
{
    Vec vec;
    char flag;
};
struct Fesl4404Entry
{
    FeslBuffer buffer;
    FeslObject object;
    Fesl4404Values values;
};
// Copies a range of Fesl records into uninitialized storage.

#pragma pointers_to_members(full_generality, multiple_inheritance)
struct Fesl4404OnlineFeatures;
typedef void (Fesl4404OnlineFeatures::*Method)(void *, int);
void FUN_00431FA0();
struct Payload
{
    unsigned words[4];
};
struct Fesl4404Callback
{
    void (*fn)();
    Fesl4404OnlineFeatures *context;
    Payload payload;
    __forceinline Fesl4404Callback(Fesl4404OnlineFeatures *p, Method m)
    {
        memset(&payload, 0, sizeof(payload));
        Payload source;
        memcpy(&source, &m, sizeof(m));
        source.words[2] = payload.words[2];
        source.words[3] = payload.words[3];
        fn = FUN_00431FA0;
        context = p;
        memcpy(&payload, &source, sizeof(payload));
    }
};
struct Request
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6(void *, const Fesl4404Callback &, int);
};
struct Fesl4404Class
{
    void FUN_00433700(Fesl::TxnPacket *, Fesl4404OnlineFeatures *, Method, int, int);
};
struct Service
{
    virtual Fesl4404Class *v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12(Fesl::TxnPacket *, void *, void *, unsigned);
};
struct Manager
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void *v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual Service *v24();
};
namespace Fesl
{
struct LegacyCommand;
extern LegacyCommand g_achiCmdAchievementStatusChange;
} // namespace Fesl
struct Fesl4404OnlineFeatures
{
    void FUN_00441FE0();
    __declspec(noalias) void FUN_0043C480(void **, unsigned *);
    void FUN_0043DA00(void *, int);
    void FUN_00442090(void *, int);
};
struct V2
{
    virtual void a();
    virtual void b();
    virtual __int64 c();
};
struct V1
{
    virtual void a();
    virtual void b();
    virtual void c();
    virtual void d();
    virtual void e();
    virtual void f();
    virtual void g();
    virtual void h();
    virtual void i();
    virtual void j();
    virtual V2 *k();
};
struct Fesl4404ClassA
{
    int pad0[13];
    Manager *manager;
    void FUN_004420E0();
};
// Registers a callback and submits the pending data or falls back to the next
// request.

extern int DAT_00AE5858;

struct TreePayload
{
    int vtable;
    __int64 unk08;
    __int64 unk10;
    TreePayload(const TreePayload &other) throw() : vtable((int)&DAT_00AE5858), unk08(other.unk08), unk10(other.unk10)
    {
    }
};

struct FeslRBNode
{
    FeslRBNode *left;
    FeslRBNode *right;
    FeslRBNode *parent;
    unsigned char color;
    unsigned char pad[3];
    TreePayload payload;
};

struct FeslTreeAllocator
{
    void *FUN_0041CE80(unsigned size, int flags);
};

struct FeslTree
{
    char pad[0x18];
    FeslTreeAllocator allocator;
    __forceinline FeslRBNode *DoCreateNode(const TreePayload &val)
    {
        FeslRBNode *node = (FeslRBNode *)allocator.FUN_0041CE80(sizeof(FeslRBNode), 0);
        new (&node->payload) TreePayload(val);
        return node;
    }
    FeslRBNode *FUN_00442E20(FeslRBNode *src, FeslRBNode *parent);
};

// Allocates and clones a single red-black tree node and its payload, attaching
// it to parent.

struct Fesl4404TreeNode
{
    Fesl4404TreeNode *left;
    Fesl4404TreeNode *right;
    Fesl4404TreeNode *parent;
    int color;
    unsigned key;
};
struct Tree
{
    int unk0;
    Fesl4404TreeNode *head;
    Fesl4404TreeNode *first;
    Fesl4404TreeNode *root;
    int unk10;
    int count;
    struct Allocator
    {
        void *FUN_0041CE80(unsigned, int);
    } allocator;
};
struct Fesl4404Result
{
    Fesl4404TreeNode *node;
    bool inserted;
};
Fesl4404TreeNode *FUN_00421120(Fesl4404TreeNode *);
void FUN_00421200(Fesl4404TreeNode *, Fesl4404TreeNode *, void *, int);
// Inserts a key into an ordered tree if it is absent.

namespace FESL
{
void FUN_00443210();
struct Object
{
    Object *Destroy(unsigned char flags);
};
void Free(void *p, int size);
} // namespace FESL

// Runs FUN_00443210, then frees this allocation when flags bit 0 is set.

typedef struct
{
    int pad[3];
    void *value;
    void FUN_00442330(void *value);
} Unnamed;
void __fastcall FUN_00425580(unsigned char *self);

// Calls the virtual accessor, processes its field, and resets the returned
// object.

struct Fesl4404Node
{
    Fesl4404Node *first;
    Fesl4404Node *next;
    int pad08[2];
    struct Inner
    {
        void FUN_004424E0();
    } inner;
};
struct Fesl4404Owner
{
    int pad[6];
    struct Inner
    {
        void FUN_0041CEC0(Fesl4404Node *, int);
    } inner;
    void FUN_00442330(Fesl4404Node *node);
};

// From src/ThirdParty_Fesl/0x004407C0_FUN_004407C0.cpp
// FUNCTION: 0x004407C0
void Fesl4404RecordVector::FUN_004407C0()
{
    Fesl4404Record *p = first;
    while (p != last)
    {
        if (!p->active)
        {
            Fesl4404Record *next = p + 1;
            if (next < last)
                FUN_0043CBE0((char *)next, (char *)last, (char *)p);
            --last;
            Fesl4404Record *q = last;
            q->dateVtable = &DAT_00AE8840;
            _ReadWriteBarrier();
            q->vtable = &DAT_00AE56F8;
            FeslVector *v = &q->values;
            v->FUN_00438ED0(v->first, v->last);
            if (v->first)
                v->alloc.FUN_0041CEC0(v->first, (v->cap - v->first) * 32);
            char *s = q->text;
            int n = q->textCapacity - s;
            if (n > 1 && s)
                q->textAlloc.FUN_0041CEC0(s, n);
        }
        else
            ++p;
    }
}

// From src/ThirdParty_Fesl/0x004409A0_FUN_004409A0.cpp
// FUNCTION: 0x004409A0
void FUN_004409A0(Fesl4404Entry **out, Fesl4404Entry *first, Fesl4404Entry *last, Fesl4404Entry *dest)
{
    *out = dest;
    if (first != last)
    {
        char *cursor = (char *)first + 0x4c;
        do
        {
            Fesl4404Entry *p = *out;
            if (p)
            {
                p->buffer.begin = 0;
                p->buffer.current = 0;
                p->buffer.end = 0;
                p->buffer.alloc.vfunction8((cursor - 0x40));
                p->buffer.FUN_00433270(first->buffer.begin, *(char **)(cursor - 0x48));
                p->object.FeslObject::FeslObject((FeslObject *)(cursor - 0x3c));
                FeslObject *obj = &p->object;
                Fesl4404Values *v = (Fesl4404Values *)((char *)obj + 64);
                obj->vtable = &DAT_00AE5758;
                v->vec.a = 0;
                v->vec.b = 0;
                v->vec.c = 0;
                v->vec.alloc.vfunction8("EASTL vector");
                ((Stub *)&v->vec.alloc)->NoOp_4("EASTL vector_map");
                obj->unk3C = ((FeslObject *)(cursor - 0x3c))->unk3C;
                v->vec.FUN_0043FD80((Vec *)(cursor + 4));
                char c = *(cursor + 0x14);
                first = (Fesl4404Entry *volatile &)first;
                v->flag = c;
            }
            ++*out;
            ++first;
            cursor += 100;
        } while (first != last);
    }
}

// From src/ThirdParty_Fesl/0x004420E0_FUN_004420E0.cpp
// FUNCTION: 0x004420E0
void Fesl4404ClassA::FUN_004420E0()
{

    Fesl4404OnlineFeatures *self;
    {
        Method m = &Fesl4404OnlineFeatures::FUN_0043DA00;
        Request *request = (Request *)manager->v24()->v0();
        self = (Fesl4404OnlineFeatures *)((char *)this - 8);
        request->v6(reinterpret_cast<int *>(&Fesl::g_achiCmdAchievementStatusChange), Fesl4404Callback(self, m), 0);
        void *data;
        unsigned size = 0;
        self->FUN_0043C480(&data, &size);
        unsigned length = size;
        if (length > 0)
        {
            Fesl::TxnPacket fields;
            struct
            {
                __int64 value;
                int valid;
            } key = {0, 0};
            key.value = ((V1 *)reinterpret_cast<Manager *>(DAT_00C1D9E4)->v18())->k()->c();
            key.valid = 1;
            Service *service = reinterpret_cast<Manager *>(DAT_00C1D9E4)->v24();
            service->v12(&fields, &key, data, length);
            reinterpret_cast<Manager *>(DAT_00C1D9E4)
                ->v24()
                ->v0()
                ->FUN_00433700(&fields, self, &Fesl4404OnlineFeatures::FUN_00442090, 0, 10000);
            Fesl::Allocator::GetInstance()->vf08_Free(data, 2);
            return;
        }
    }
    self->FUN_00441FE0();
}

// Recursively processes each linked node, invokes its embedded handlers, then
// releases it. From src/ThirdParty_Fesl/0x00442330_FUN_00442330.cpp
// FUNCTION: 0x00442330
void Fesl4404Owner::FUN_00442330(Fesl4404Node *node)
{
    while (node)
    {
        FUN_00442330(node->first);
        Fesl4404Node *next = node->next;
        node->inner.FUN_004424E0();
        inner.FUN_0041CEC0(node, 0x28);
        node = next;
    }
}

// From src/ThirdParty_Fesl/0x00442E20_FUN_00442E20.cpp
// FUNCTION: 0x00442E20
FeslRBNode *FeslTree::FUN_00442E20(FeslRBNode *src, FeslRBNode *parent)
{
    FeslRBNode *node = DoCreateNode(src->payload);
    node->left = 0;
    node->right = 0;
    node->parent = parent;
    node->color = src->color;
    return node;
}

// From src/ThirdParty_Fesl/0x00442F90_FUN_00442F90.cpp
// FUNCTION: 0x00442F90
void __fastcall FUN_00442F90(Tree *self, void *, Fesl4404Result *out, unsigned *key, int unused)
{
    Fesl4404TreeNode *parent = (Fesl4404TreeNode *)&self->head;
    Fesl4404TreeNode *node = self->root;
    bool less = true;
    while (node)
    {
        parent = node;
        less = *key < node->key;
        node = less ? node->right : node->left;
    }
    Fesl4404TreeNode *insertionParent = parent;
    if (less)
    {
        if (parent != self->first)
        {
            parent = FUN_00421120(parent);
        }
        else
        {
            int side = parent != (Fesl4404TreeNode *)&self->head && *key >= parent->key;
            Fesl4404TreeNode *n = (Fesl4404TreeNode *)self->allocator.FUN_0041CE80(20, 0);
            if (&n->key)
                n->key = *key;
            FUN_00421200(n, parent, &self->head, side);
            ++self->count;
            out->node = n;
            out->inserted = true;
            return;
        }
    }
    if (parent->key < *key)
    {
        int side = insertionParent != (Fesl4404TreeNode *)&self->head && *key >= insertionParent->key;
        Fesl4404TreeNode *n = (Fesl4404TreeNode *)self->allocator.FUN_0041CE80(20, 0);
        if (&n->key)
            n->key = *key;
        FUN_00421200(n, insertionParent, &self->head, side);
        ++self->count;
        out->node = n;
        out->inserted = true;
        return;
    }
    out->node = parent;
    out->inserted = false;
}

// From src/ThirdParty_Fesl/0x00443580_FUN_00443580.cpp
// FUNCTION: 0x00443580
FESL::Object *FESL::Object::Destroy(unsigned char flags)
{
    FUN_00443210();
    if ((flags & 1) != 0)
        FESL::Free(this, 0x130);
    return this;
}

// From src/ThirdParty_Fesl/0x00443A90_FUN_00443A90.cpp
// FUNCTION: 0x00443A90
void __fastcall FUN_00443A90(void *self)
{
    typedef unsigned char *(__thiscall * Accessor)(void *);
    unsigned char *object = (*(Accessor **)self)[1](self);
    Unnamed *field = (Unnamed *)(object + 0xe0);
    field->FUN_00442330(field->value);
    FUN_00425580(object);
}
