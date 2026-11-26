#include <string.h>

namespace Physics { struct MemoryReadStream { MemoryReadStream* vfunction8(const char*); }; }
void __stdcall FUN_0041CEC0(void*, int);
struct FeslBuffer { char *begin, *current, *end; Physics::MemoryReadStream alloc; void FUN_00433270(const char*, const char*); };
namespace Fesl { struct FeslDateTime { int pad0[15]; int unk3C[15]; FeslDateTime* FUN_0043C3A0(const FeslDateTime&); }; }
struct FeslRecord { FeslBuffer buffer; Fesl::FeslDateTime date; void FUN_0043A510(); };
struct Range;
struct Pair { void* first; bool second; };
struct FUN_004408B0_Obj { Pair FUN_004408B0(const Range*); };
struct FUN_00440D80_Obj { char pad0[0x40]; FUN_004408B0_Obj tree; void FUN_00440D80(const Fesl::FeslDateTime&); };
// Copies a date-time record into the keyed collection.

struct List { List* next; List* prev; void FUN_0043A8C0(); };
struct FeslList { FeslList* next; FeslList* prev; void Clear(); };
struct FeslDate { FeslDate* next; FeslDate* prev; ~FeslDate(); };
namespace Fesl { struct FeslDate { FeslDate* next; FeslDate* prev; ~FeslDate(); void FeslDate_Constructor_or_Destructor(); }; }
struct FeslContext { void FUN_0042E390(int); };
struct Service { virtual FeslContext* get() = 0; };
struct Manager { virtual void f00()=0; virtual void f04()=0; virtual void f08()=0; virtual void f0c()=0; virtual void f10()=0; virtual void f14()=0; virtual void f18()=0; virtual void f1c()=0; virtual void f20()=0; virtual void f24()=0; virtual void f28()=0; virtual void f2c()=0; virtual void f30()=0; virtual void f34()=0; virtual void f38()=0; virtual void f3c()=0; virtual void f40()=0; virtual void f44()=0; virtual void f48()=0; virtual void f4c()=0; virtual void f50()=0; virtual void f54()=0; virtual void f58()=0; virtual void f5c()=0; virtual Service* get()=0; };
extern Manager* DAT_00C1D9E4;
struct FeslObject { void FUN_00441010(); };
// Clears lists and disconnects the object from its context.

// Tree node stand-in: links at +0, +4, +8 (as FUN_004210E0 reads them), and an interface
// member at +0x10 whose vftable is stored when the node is torn down.
struct TreeNodeIface {
    virtual ~TreeNodeIface() {}
};
struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    int color;
    TreeNodeIface iface;
};

// Allocator object at tree+0x18: its method frees a node (stdcall, ecx = this, unused).
struct FeslAllocator {
    void __thiscall FUN_0041CEC0(void *p, int unused);
};

// Callees (declarations from the packet; verified against their matched files).
TreeNode* FUN_004210E0(TreeNode* node);
void FUN_00425630(void* node, void* head);

// Tree stand-in: head sentinel at +4, element count at +0x14, allocator at +0x18.
struct FeslTree {
    int pad0;
    TreeNode* head;        // +4 (this+4 is the sentinel the nodes link to)
    int pad8[3];
    int count;             // +0x14
    FeslAllocator alloc;   // +0x18

    void FUN_00442250(int* out, int value);
    int FUN_00442E80(int param);
};

// Removes the node 'param' from the tree when it is not the head sentinel.

struct Node { Node* left; Node* right; };
struct Owner {
    int unk0;
    Node* left;
    Node* right;
    Node* root;
    char unk10;
    int count;
    void FUN_00442330(Node*);
    Node* FUN_00442EE0(Node*, Node**);
    Owner& FUN_004433C0(const Owner&);
};
// Copies the tree and its element count from another owner.

struct Src;
struct FeslFields { int pad[16]; void* FUN_00424460(unsigned char*, int); };
struct FUN_004244C0_Class { void Init(); };
struct Sink { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(FeslFields*,int,int,int,int,int,int); };
struct Mid { virtual void v0(); virtual Sink* v1(); };
Mid* FUN_0041E250();
namespace Fesl { struct Allocator { static int GetInstance(); virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual unsigned char* alloc(int,int); virtual void free(void*,int); }; }
struct Fesl_Holder { void FUN_00443B80(Src*,const int*); void FUN_00443C70(int,int,const int*); };
// Allocates a buffer, fills it through the service and submits the resulting fields.

// From src/ThirdParty_Fesl/0x00440D80_FUN_00440D80.cpp
// FUNCTION: 0x00440D80
void FUN_00440D80_Obj::FUN_00440D80(const Fesl::FeslDateTime& value) {
 Physics::MemoryReadStream a;
 Physics::MemoryReadStream* p = a.vfunction8("EASTL basic_string");
 const char* s = (const char*)value.unk3C;
 FeslBuffer key;
 key.begin = 0; key.current = 0; key.end = 0;
 key.alloc.vfunction8((const char*)p);
 key.FUN_00433270(s, s + strlen(s));
 FeslRecord record;
 record.buffer.begin = 0; record.buffer.current = 0; record.buffer.end = 0;
 record.buffer.alloc.vfunction8((const char*)&key.alloc);
 record.buffer.FUN_00433270(key.begin, key.current);
 record.date.FUN_0043C3A0(value);
 tree.FUN_004408B0((const Range*)&record);
 record.FUN_0043A510();
 int size = key.end - key.begin;
 if (size > 1 && key.begin) ((void (__thiscall *)(Physics::MemoryReadStream*, void*, int))FUN_0041CEC0)(&key.alloc, key.begin, size);
}

// From src/ThirdParty_Fesl/0x004411A0_FUN_004411A0.cpp
// FUNCTION: 0x004411A0
void __fastcall FUN_004411A0(char* p) {
 List* a=(List*)(p+0x7c); a->FUN_0043A8C0(); a->next=a; a->prev=a;
 Fesl::FeslDate* b=(Fesl::FeslDate*)(p+0x8c); b->~FeslDate(); b->next=b; b->prev=b;
 Fesl::FeslDate* c=(Fesl::FeslDate*)(p+0x5c); c->FeslDate_Constructor_or_Destructor(); c->next=c; c->prev=c;
 a=(List*)(p+0x4c); a->FUN_0043A8C0(); a->next=a; a->prev=a;
 b=(Fesl::FeslDate*)(p+0x6c); b->~FeslDate(); b->next=b; b->prev=b;
 FeslList* d=(FeslList*)(p+0xf8); d->Clear(); d->next=d; d->prev=d;
 FeslDate* e=(FeslDate*)(p+0xec); e->~FeslDate(); e->next=e; e->prev=e;
 FeslContext* ctx=DAT_00C1D9E4->get()->get(); if(ctx) ctx->FUN_0042E390((int)(p-8));
 ((FeslObject*)(p-8))->FUN_00441010(); *(int*)(p+0x40)=2;
}

// From src/ThirdParty_Fesl/0x00442E80_FUN_00442E80.cpp
// FUNCTION: 0x00442E80
int FeslTree::FUN_00442E80(int param)
{
    FUN_00442250(&param, param);
    TreeNode* node = (TreeNode*)param;
    if (node != (TreeNode*)((char*)this + 4)) {
        count = count - 1;
        FUN_004210E0(node);
        FUN_00425630(node, (char*)this + 4);
        node->iface.TreeNodeIface::~TreeNodeIface();
        alloc.FUN_0041CEC0(node, 0x28);
        return 1;
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x004433C0_FUN_004433C0.cpp
// FUNCTION: 0x004433C0
Owner& Owner::FUN_004433C0(const Owner& other) {
    if (this != &other) {
        FUN_00442330(root);
        left = (Node*)&left;
        right = (Node*)&left;
        root = 0;
        unk10 = 0;
        count = 0;
        if (other.root) {
            Node* n;
            n = FUN_00442EE0(other.root, &left);
            root = n;
            Node* p = root;
            while (p->left) p = p->left;
            left = p;
            p = root;
            while (p->right) p = p->right;
            right = p;
            count = other.count;
        }
    }
    return *this;
}

// From src/ThirdParty_Fesl/0x00443C70_FUN_00443C70.cpp
// FUNCTION: 0x00443C70
void Fesl_Holder::FUN_00443C70(int a,int count,const int* values) {
 int size=(count+8)*32;
 unsigned char* p=((Fesl::Allocator*)Fesl::Allocator::GetInstance())->alloc(size,2);
 FeslFields src;
 src.FUN_00424460(p,size);
 FUN_0041E250()->v1()->v10(&src,0,0,0,0,a,count);
 FUN_00443B80((Src*)&src,values);
 ((Fesl::Allocator*)Fesl::Allocator::GetInstance())->free(p,2);
 ((FUN_004244C0_Class*)&src)->Init();
}
