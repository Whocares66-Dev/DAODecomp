#include <intrin.h>
#include "Stub.h"
#include <string.h>
#include "Physics/IPhysicsTriggerReport.h"  // verified class header (tools/adopt.py)

typedef void (__thiscall *FeslVirtualMethod)(void*, int, int, int, int);

extern int DAT_00AE1A8C, DAT_00AE199C, DAT_00AE57B0, DAT_00AE57A8, DAT_00AE5774, DAT_00AE570C, DAT_00AE5760, DAT_00AE5720, DAT_00AE52EC, DAT_00AE1C00, DAT_00AE55F0;
class FUN_0041E300 { public: void Remove(int); };
class FeslContainer { public: void Remove(int); };
extern FUN_0041E300* DAT_00C1D9E4;
extern FeslContainer* DAT_00C1DA20;
void __stdcall FUN_0041CEC0(void*, int);
struct FeslRecord { char data[100]; };
void __stdcall FUN_0043F250(FeslRecord*, FeslRecord*);
class FeslList { public: void Clear() throw(); __forceinline ~FeslList() throw() { Clear(); } int pad[3]; };
class List { public: void FUN_0043A8C0(); void FUN_0043F110(); };
class FeslDate { public: int pad[3]; ~FeslDate() throw(); };
namespace Fesl { class FeslDate { public: int pad[3]; ~FeslDate() throw(); }; }
struct FeslAllocator { int unk0; int* unk4; void FUN_0041CEC0(void*, int); __forceinline void release(int* p, int* const& end) { if(p != unk4) FUN_0041CEC0(p,(end-p)*4); } };
// Data base of the buffer identified by vtable DAT_00AE52EC.
// The table tag records identity without proposing an unknown source class name.
template<const int& Table> struct StorageForVtable;
template<> struct StorageForVtable<DAT_00AE52EC> {
 int* unk4; int* unk8; int* unkC; FeslAllocator unk10;
 int pad18[10];
 __forceinline ~StorageForVtable() throw() { if(unk4) unk10.release(unk4,unkC); }
};
struct FeslBuffer: StorageForVtable<DAT_00AE52EC> {
 virtual ~FeslBuffer() throw() { _ReadWriteBarrier(); unk8=unk4; }
};
// Each type is identified by its observed vtable; these are not proposed source names.
template<const int& Table> struct ReceiverForVtable;
template<const int& Table> struct ListBase {
 __forceinline virtual ~ListBase() throw() {}
 virtual int vf04()=0;
 virtual void* vf08(const char*)=0;
 virtual void* vf0C(int)=0;
 virtual void vf10(void*)=0;
};
template<> struct ReceiverForVtable<DAT_00AE570C>: ListBase<DAT_00AE570C> {
 virtual ~ReceiverForVtable() throw() { list.FUN_0043A8C0(); }
 virtual int vf04(); virtual void* vf08(const char*); virtual void* vf0C(int); virtual void vf10(void*);
 List list; int pad[2];
};
template<> struct ReceiverForVtable<DAT_00AE5720>: ListBase<DAT_00AE5720> {
 virtual ~ReceiverForVtable() throw() {}
 virtual int vf04(); virtual void* vf08(const char*); virtual void* vf0C(int); virtual void vf10(void*);
 Fesl::FeslDate list;
};
template<> struct ReceiverForVtable<DAT_00AE5760>: ListBase<DAT_00AE5760> {
 virtual ~ReceiverForVtable() throw() { list.FUN_0043F110(); }
 virtual int vf04(); virtual void* vf08(const char*); virtual void* vf0C(int); virtual void vf10(void*);
 List list; int pad[2];
};
struct FeslBase { virtual ~FeslBase() throw(); };
template<> struct ReceiverForVtable<DAT_00AE55F0>: FeslBase {
 __forceinline virtual ~ReceiverForVtable() throw() {}
};
template<> struct ReceiverForVtable<DAT_00AE1A8C> {
 __forceinline virtual ~ReceiverForVtable() throw() {}
};
template<> struct ReceiverForVtable<DAT_00AE199C> {
 __forceinline virtual ~ReceiverForVtable() throw() {}
};
struct FeslVector {
 FeslRecord *begin, *end, *cap; int allocator;
 __forceinline ~FeslVector() throw() {
  typedef void (__thiscall *RangeFn)(void*, FeslRecord*, FeslRecord*);
  ((RangeFn)FUN_0043F250)(this,begin,end);
  FeslRecord** v=&begin;
  if(*v) ((void (__thiscall *)(void*,void*,int))FUN_0041CEC0)(v+3,*v,(*(v+2)-*v)*100);
 }
};
template<> class ReceiverForVtable<DAT_00AE57B0>: public ReceiverForVtable<DAT_00AE55F0>, public ReceiverForVtable<DAT_00AE1A8C>, public ReceiverForVtable<DAT_00AE199C> {
public:
 char padC[0x2c]; int unk38,unk3C,unk40; char pad44[12];
 ReceiverForVtable<DAT_00AE570C> list50;
 ReceiverForVtable<DAT_00AE5760> list60;
 ReceiverForVtable<DAT_00AE5720> list70;
 ReceiverForVtable<DAT_00AE570C> list80;
 ReceiverForVtable<DAT_00AE5720> list90;
 FeslBuffer bufferA0;
 FeslVector vectorE0; int unkF0; FeslDate listF4; FeslList list100;
 virtual ~ReceiverForVtable() throw();
};
// Unregisters the object and destroys its owned lists, buffer, and vector.
// Its three vtables identify the class; no source class name is known.

#pragma intrinsic(_ReadWriteBarrier)
namespace Physics { struct MemoryReadStream { int unk0; void vfunction8(const char*); }; }
extern int DAT_00AE5758;
struct FeslObject { int unk[16]; FeslObject(const FeslObject*); };
struct Stream {
 int* unk0; int pad4[14]; int unk3C;
 int unk40[3]; Physics::MemoryReadStream unk4C; unsigned char unk50;
 void FUN_0043FD80(const int*);
 Stream* FUN_00440760(const Stream&);
};
__forceinline void init(int* v) {

 v[0] = 0; v[1] = 0; v[2] = 0;
 ((Physics::MemoryReadStream*)(v + 3))->vfunction8("EASTL vector");
 ((Stub*)(v + 3))->NoOp_4("EASTL vector_map");
}
__forceinline void copy(int* dst, const int* src) {
 ((Stream*)dst)->FUN_0043FD80(src);
 unsigned char flag = *((const unsigned char*)src + 16);
 _ReadWriteBarrier();
 *((unsigned char*)dst + 16) = flag;
}
// Copies the base and the embedded vector map.

struct FeslStorage {
    char* begin;
    char* end;
    FeslStorage* FUN_0042A250(char*, char*);
};
struct Owner {
    char pad[0x3c];
    Owner* FUN_0043C190(const int*);
};
struct Tail {
    char pad[0x10];
    void FUN_0043FD80(const int*);
};

struct FeslValue { int unk0, unk4; __int64 unk8, unk10; bool FUN_004424F0(const FeslValue&); };
struct TreeNode { TreeNode *left, *right, *parent; unsigned char color; char pad[3]; FeslValue value; };
TreeNode* FUN_00421120(TreeNode*);
struct Result { TreeNode* node; bool inserted; };
struct FeslTree {
    int unk0; TreeNode *head, *first, *root;
    void FUN_00442370(TreeNode**, TreeNode*, FeslValue*, int);
    Result* FUN_00442400(Result*, FeslValue*, int);
};
bool FeslValue::FUN_004424F0(const FeslValue& other) {
    if (unk10 < other.unk10) return 1;
    return unk10 == other.unk10 && unk8 < other.unk8;

}



// Inserts a value into an ordered tree if it is absent.

struct FUN_00442580 {
    char pad0[0x34];
    char unk34[0x80];
    char padB4[4];
    unsigned unkB8;
    unsigned unkBC;
    void Set(char*, unsigned, unsigned);
};
// Copies a string into the object and stores two values.

struct Key { int a, b; };
struct Item { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void GetKey(Key*); };
struct Node { virtual void f0(); virtual Item* Get(); Node* next; };

// Searches the linked items for a matching nonzero key.

void __cdecl operator delete(void*);

namespace Physics {

}

struct Copy36 { int values[9]; };
#pragma pack(push, 1)
typedef struct {
    int unk0;
    char unk4[128];
    int unk84;
    int unk88, unk8C, unk90, unk94, unk98;
    char unk9C[12];
    unsigned char unkA8;
    char padA9[7];
    int unkB0, unkB4;
    char unkB8;
    Copy36 unkB9;
    unsigned char unkDD;
    void* FUN_00442970(const void* source);
} Data;
#pragma pack(pop)
// Copies the populated fields of an object.

extern void* __fastcall FUN_00420DC0(int*, void*, unsigned);
extern int DAT_00AE59C0;
extern int DAT_00AE59B0;
struct Node12 { int* vtable; Node12* next; int unk8; };
struct Node264 { int* vtable; Node264* next; int unk8[64]; };
// Allocates a block of nodes and links them into a free list.

struct FeslVtable {
    void* slots[13];
    void (__thiscall *invoke)(void*, int, int, int, int);
};
// Forwards three arguments to virtual slot 0x34 with a zero third argument.

// From src/ThirdParty_Fesl/0x00440450_FUN_00440450.cpp
// FUNCTION: 0x00440450
ReceiverForVtable<DAT_00AE57B0>::~ReceiverForVtable() throw() {
 DAT_00C1D9E4->Remove((int)(ReceiverForVtable<DAT_00AE1A8C>*)this);
 DAT_00C1DA20->Remove((int)(ReceiverForVtable<DAT_00AE199C>*)this);
 unk38=0; unk3C=0; unk40=0;
}

// From src/ThirdParty_Fesl/0x00440760_FUN_00440760.cpp
// FUNCTION: 0x00440760
Stream* Stream::FUN_00440760(const Stream& other) {
 ((FeslObject*)this)->FeslObject::FeslObject((const FeslObject*)&other);
 unk0 = &DAT_00AE5758;
 init(unk40);
 unk3C = other.unk3C;
 copy(unk40, other.unk40);
 return this;
}

// From src/ThirdParty_Fesl/0x00440AD0_FUN_00440AD0.cpp
// FUNCTION: 0x00440AD0
int* FUN_00440AD0(int* a, int* b, int* c) {
    if (b != a) {
        int* q = c + 0x13;
        int* p = b + 0x13;
        do {
            b = b + -0x19;
            c = c + -0x19;
            p = p + -0x19;
            q = q + -0x19;
            if (b != c) ((FeslStorage*)c)->FUN_0042A250((char*)*b, (char*)p[-0x12]);
            ((Owner*)(q - 0xf))->FUN_0043C190(p - 0xf);
            q[0] = p[0];
            ((Tail*)(q + 1))->FUN_0043FD80(p + 1);
            *((char*)q + 0x14) = *((char*)p + 0x14);
        } while (b != a);
    }
    return c;
}

// From src/ThirdParty_Fesl/0x00442400_FUN_00442400.cpp
// FUNCTION: 0x00442400
Result* FeslTree::FUN_00442400(Result* out, FeslValue* value, int unused) {
    FeslValue* key = value;
    TreeNode* node = root;
    TreeNode* parent = (TreeNode*)&head;
    bool less = true;
    while (node) {
        less = key->FUN_004424F0(node->value);
        parent = node;
        node = less ? node->right : node->left;
    }
    node = parent;
    if (less) {
        if (parent != first) {
            parent = FUN_00421120(parent);
        } else {
            FUN_00442370((TreeNode**)&value, node, key, 0);
            out->node = (TreeNode*)value; out->inserted = true; return out;
        }
    }
    if (parent->value.FUN_004424F0(*key)) {
        FUN_00442370((TreeNode**)&value, node, key, 0);
        out->node = (TreeNode*)value; out->inserted = true; return out;
    }
    out->node = parent; out->inserted = false; return out;
}

// From src/ThirdParty_Fesl/0x00442580_FUN_00442580.cpp
// FUNCTION: 0x00442580
void FUN_00442580::Set(char* source, unsigned first, unsigned second) {
    char* dest = unk34;
    if (source == 0) *dest = 0;
    else strncpy(dest, source, 0x80);
    _ReadWriteBarrier();
    unkB8 = first;
    unkBC = second;
}

// From src/ThirdParty_Fesl/0x00442810_FUN_00442810.cpp
// FUNCTION: 0x00442810
Item* __fastcall FUN_00442810(void* context, void*, Key* key) {
    Item* result = 0;
    if (!key) return 0;
    Node* node = *(Node**)((char*)context + 0x18);
    while (node && !result) {
        Item* item = 0;
        if (node) { item = node->Get(); node = node->next; }
        Key k;
        item->GetKey(&k);
        if ((k.b | k.a) && k.a == key->a && k.b == key->b) result = item;
    }
    return result;
}

// From src/ThirdParty_Fesl/0x00442950_FUN_00442950.cpp
// FUNCTION: 0x00442950
Physics::IPhysicsTriggerReport* Physics::IPhysicsTriggerReport::DeletingDestructor(unsigned char flags) {
    this->IPhysicsTriggerReport::~IPhysicsTriggerReport();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// From src/ThirdParty_Fesl/0x00442970_FUN_00442970.cpp
// FUNCTION: 0x00442970
void* Data::FUN_00442970(const void* source) {
    Data* dst = this;
    const Data* src = (const Data*)source;
    for (int i = 0; i < 128; ++i) dst->unk4[i] = src->unk4[i];
    dst->unk88 = src->unk88;
    dst->unk8C = src->unk8C;
    dst->unk90 = src->unk90;
    dst->unk94 = src->unk94;
    dst->unk98 = src->unk98;
    for (int j = 0; j < 12; ++j) dst->unk9C[j] = src->unk9C[j];
    dst->unkA8 = src->unkA8;
    dst->unkB0 = src->unkB0;
    dst->unkB4 = src->unkB4;
    dst->unkB8 = src->unkB8;

    dst->unkB9 = src->unkB9;
    dst->unkDD = src->unkDD;
    return dst;
}

// From src/ThirdParty_Fesl/0x00442A80_FUN_00442A80.cpp
// FUNCTION: 0x00442A80
void __fastcall FUN_00442A80(char* self, void* unused, unsigned count) {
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
        unsigned size = count * 264;
        Node264* base = (Node264*)FUN_00420DC0((int*)(self + 0x20), unused, size);
        Node264* p;
        unsigned i = count - 1;
        if (i > 0) {
          p = base;
          do {
            if (p) p->vtable = &DAT_00AE59B0;
            p->next = p + 1;

            ++p;
          } while (--i);
        }
        p = (Node264*)((char*)&base[count - 1]);
        if (p) p->vtable = &DAT_00AE59B0;
        ((Node264*)((char*)&base[count - 1]))->next = 0;
    }
}

// From src/ThirdParty_Fesl/0x00442DA0_FUN_00442DA0.cpp
// FUNCTION: 0x00442DA0
void __fastcall FUN_00442DA0(void* object, void*, const int* source) {
    int* d = (int*)((char*)object + 8);
    int z = 0;
    if (d != (int*)z) {
        d[0]=z; d[1]=z; d[2]=z; d[3]=z; d[4]=z; d[5]=z;
    }
    if (source != (int*)z) memcpy(d, source, 28);
}

// From src/ThirdParty_Fesl/0x004431B0_FUN_004431B0.cpp
// FUNCTION: 0x004431B0
void __fastcall FUN_004431B0(FeslVtable** self, void*, int a, int b, int c) {
    (*self)->invoke(self, a, b, 0, c);
}

// From src/ThirdParty_Fesl/0x004431D0_FUN_004431D0.cpp
// FUNCTION: 0x004431D0
void __fastcall FUN_004431D0(void* self, void*, int a, int b, int c) {
    FeslVirtualMethod* vtable = *(FeslVirtualMethod**)self;
    vtable[15](self, a, b, 0, c);
}
