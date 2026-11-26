#include <windows.h>
#include <string.h>

namespace GMemory { void __stdcall Free(void*); }
struct GFxArrayData {
    struct Element { int unk0; int unk4; int unk8; int unkC; };
    Element* data;
    unsigned size;
    unsigned capacity;
    void FUN_009229C0(unsigned);
    void FUN_009243E0(unsigned);
    __forceinline void ClearCapacity() {
        unsigned flags = capacity >> 30;
        if (flags) {
            bool fixed = ((flags >> 1) & 1) ? true : false;
            if (fixed) { if ((capacity & 0x3fffffff) > 0) return; }
            if (flags & 1) return;
        }
        (volatile unsigned&)capacity = capacity & 0xc0000000;
        Element* ptr = (Element* volatile&)data;
        if (ptr) GMemory::Free(ptr);
        data = 0;
    }
};
// Resizes the array and initializes newly added entries.

struct RefCounted { int unk0, unk4; LONG unk8; };
struct Callback;
struct CallbackTable { void (__thiscall *addRef)(Callback*); };
struct Callback { int unk0, unk4; CallbackTable* unk8; };
struct Value {
    int unk0;
    RefCounted* unk4;
    Callback* unk8;
    Value(const Value& other);
};
// Copies the fields and retains both referenced objects.

struct ScaleformThing;
struct IndexResult { ScaleformThing* owner; unsigned index; };
struct ScaleformThing {
    int unk00; unsigned unk04;
    int FUN_00922E00(int value);
    IndexResult FUN_00924770(int value);
};
// Returns a bounded index in this range.

namespace GMemory { void* __stdcall Alloc(unsigned int); }
struct Unnamed009223C0 { int a,b,c; char d; char pad[3]; Unnamed009223C0(const Unnamed009223C0&) throw(); };
struct Unnamed0091FE90 {
 Unnamed009223C0 elems[5]; unsigned char a50;
 Unnamed0091FE90* FUN_0091FE90(const Unnamed0091FE90&);
 void* operator new(unsigned int n) throw() { return GMemory::Alloc(n); }
};
struct Unnamed00924DD0 { int pad0[14]; Unnamed0091FE90* field38; void FUN_00924DD0(const Unnamed0091FE90& src); };
// Copies the supplied object into the existing or newly allocated object.

namespace GMemory { void __stdcall Free(void*); }
struct Obj;
struct Ops { void* unk0; void (__fastcall *release)(Obj*, int); };
struct Obj { int unk0, unk4; Ops* unk8; };
struct Smart { Obj* p; __forceinline ~Smart() { if(p) p->unk8->release(p,0); } };
struct Item { int unk0, unk4; Smart unk8; int unkC, unk10; __forceinline void Init() {unk0=0;unk4=0;unk8.p=0;unkC=0;unk10=0;} };
struct Array {
 Item* data; unsigned size, capacity; void FUN_00925040(unsigned); void FUN_00922A50(unsigned);
 __forceinline void ReserveZero(unsigned requested) {
  unsigned flags=capacity>>30;
  if(flags) {
   if((unsigned char)(flags>>1)&1) { if(requested < (capacity & 0x3fffffff)) return; }
   if(flags&1) return;
  }
  (volatile unsigned&)capacity=capacity & 0xc0000000;
  Item* ptr=(Item* volatile&)data;
  if(ptr) GMemory::Free(ptr);
  data=0;
 }
};
// Resizes an array, releasing removed entries and clearing new entries.

namespace GMemory { void* __stdcall Alloc(unsigned int); }
template<class T> class GArrayDataBase { public: T* data; unsigned size; unsigned capacity; void Resize(unsigned); __forceinline void PushBack(T p) { unsigned n = size + 1; Resize(n); data[n - 1] = p; } };
struct Block { char data[0x200]; Block* next; };
struct State { char* current; char* start; char* end; char* previous; GArrayDataBase<Block*> blocks; Block* freeBlocks; };
// Allocates or reuses a block and records it in the block array.

struct Entry {
    int fields[4];
    void FUN_00983480(const void*);
};

struct ScaleformArray {
    Entry* data;
    unsigned size;
    void FUN_00924320(unsigned);
    void Append(const void*);
};

// Appends one entry and copies its 16-byte payload into the array.

struct Node;
struct NodeOps {
    void* unk0;
    void (__fastcall *release)(Node* self, int flag);
};
struct Node {
    int unk0;
    int unk4;
    NodeOps* ops;
};
struct Elem {
    int unk0;
    int unk4;
    Node* node;
    int unkC;
    int unk10;
};

struct ElemArray {
    Elem* data;
    int size;
    void FUN_00925040(int n);
    void FUN_00926580(int index);
};

// Removes the element at index, releasing its node, and shifts the rest down.

struct RefObj;
struct RefOps { void (__thiscall *fn)(RefObj*); };
struct RefObj { int unk0; int unk4; RefOps* ops; };

struct Pair { int a; int b; };

struct Elem20 {
    Pair ab;
    RefObj* ref;
    int d;
    int e;
};

struct Elem20Array {
    Elem20* data;
    unsigned size;
    void FUN_00925040(unsigned n);
    // Inserts an element at index, shifting later ones up and addref'ing its ref.
    void InsertAt(unsigned index, const Elem20& v);
};

namespace GMemory { void __stdcall Free(void*); }
struct Data { unsigned length; unsigned capacity; volatile long refs; char text[1]; };
struct Object {
    Data* data;
    char pad[0xec];
    Object* unkF0;
    Object* FUN_0090F2A0(const char*);
    void FUN_009252F0(Object*);
    void FUN_00926AA0(const char*);
};
// Constructs a string and passes it to the object at offset 0xF0.

// Callee at 0x009265F0 (unnamed): a thiscall on the object at +0, two stack arguments.
class Target {
public:
    void FUN_009265F0(unsigned int a, void* b);
};

// Holds a pointer to a Target at +0 and an unsigned value at +4.
// Forwards its argument together with the value at +4 to the Target.
class Holder {
public:
    Target* target;   // +0
    unsigned int val; // +4
    void FUN_009270F0(void* p);
};

struct Inner { unsigned char unk0; void FUN_00983360(); };
struct Queue { unsigned current; unsigned limit; void FUN_00926290(); };
struct Owner { int pad0[2]; Queue queue; void FUN_00927410(); };

// From src/ThirdParty_Scaleform/0x009243E0_FUN_009243E0.cpp
// FUNCTION: 0x009243E0
void GFxArrayData::FUN_009243E0(unsigned n) {
    unsigned old = size;
    unsigned count = capacity & 0x3fffffff;
    size = n;
    if (!n) ClearCapacity();
    else if (n > count || n <= count / 2) FUN_009229C0(n + (n >> 2));
    for (unsigned i = old; i < n; ++i) {
        Element* p = data + i;
        if (p) p->unk4 = -1;
    }
}

// From src/ThirdParty_Scaleform/0x00924650_FUN_00924650.cpp
// FUNCTION: 0x00924650
Value::Value(const Value& other) {
    unk0 = other.unk0;
    unk4 = other.unk4;
    InterlockedExchangeAdd(&unk4->unk8, 1);
    Callback* p = other.unk8;
    if (p) p->unk8->addRef(p);
    unk8 = other.unk8;
}

// From src/ThirdParty_Scaleform/0x00924770_FUN_00924770.cpp
// FUNCTION: 0x00924770
IndexResult ScaleformThing::FUN_00924770(int value) {
    int index = FUN_00922E00(value);
    IndexResult result;
    result.owner = this;
    result.index = 0;
    if (index < 0) result.index = 0;
    else if ((unsigned)index >= unk04) result.index = unk04 - 1;
    else result.index = index;
    return result;
}

// From src/ThirdParty_Scaleform/0x00924DD0_FUN_00924DD0.cpp
// FUNCTION: 0x00924DD0
void Unnamed00924DD0::FUN_00924DD0(const Unnamed0091FE90& src) {
 if (!field38) {
 field38 = new Unnamed0091FE90(src); return; }
 field38->FUN_0091FE90(src);
}

// From src/ThirdParty_Scaleform/0x00925040_FUN_00925040.cpp
// FUNCTION: 0x00925040
void Array::FUN_00925040(unsigned n) {
 unsigned old=size; size=n;
 for(unsigned i=n; i<old; ++i) data[i].~Item();
 unsigned cap=capacity & 0x3fffffff;
 if(!n) ReserveZero(n);
 else if(size>cap || size<=(cap>>1)) FUN_00922A50(size+(size>>2));
 for(unsigned i=old; i<n; ++i) { Item* p=data+i; if(p) p->Init(); }
}

// From src/ThirdParty_Scaleform/0x00925520_FUN_00925520.cpp
// FUNCTION: 0x00925520
void __fastcall FUN_00925520(State* s) {
    Block* block = s->freeBlocks;
    if (block) s->freeBlocks = block->next;
    else block = (Block*)GMemory::Alloc(0x204);
    if (block) {
        s->blocks.PushBack(block);
        char* oldEnd = s->end;
        char* newEnd = (char*)block + 0x200;
        s->start = (char*)block;
        s->previous = oldEnd - 0x10;
        s->end = newEnd;
        s->current = (char*)block;
    } else s->current -= 0x10;
}

// From src/ThirdParty_Scaleform/0x00926260_FUN_00926260.cpp
// FUNCTION: 0x00926260
void ScaleformArray::Append(const void* value)
{
    unsigned count = size + 1;
    FUN_00924320(count);
    data[count - 1].FUN_00983480(value);
}

// From src/ThirdParty_Scaleform/0x00926580_FUN_00926580.cpp
// FUNCTION: 0x00926580
void ElemArray::FUN_00926580(int index)
{
    if (size == 1) {
        FUN_00925040(0);
        return;
    }
    Node** slot = &data[index].node;
    if (*slot)
        (*slot)->ops->release(*slot, 0);
    memmove(&data[index], &data[index + 1], (size - index - 1) * sizeof(Elem));
    size--;
}

// From src/ThirdParty_Scaleform/0x009265F0_FUN_009265F0.cpp
// FUNCTION: 0x009265F0
void Elem20Array::InsertAt(unsigned index, const Elem20& v)
{
    FUN_00925040(size + 1);
    if (index < size - 1)
        memmove(&data[index + 1], &data[index], (size - index - 1) * sizeof(Elem20));
    Elem20* p = &data[index];
    if (p) {
        int b = v.ab.b;
        p->ab.a = v.ab.a;
        p->ab.b = b;
        RefObj* r = v.ref;
        if (r) {
            RefOps* o = r->ops;
            void (__thiscall *f)(RefObj*) = o->fn;
            f(r);
        }
        p->ref = v.ref;
        p->d = v.d;
        p->e = v.e;
    }
}

// From src/ThirdParty_Scaleform/0x00926AA0_FUN_00926AA0.cpp
// FUNCTION: 0x00926AA0
void Object::FUN_00926AA0(const char* s) {
    if (unkF0) {
        Object* p = (Object*)&s;
        p->FUN_0090F2A0(s);
        unkF0->FUN_009252F0(p);
        Data* data = *(Data**)&s;
        if (InterlockedExchangeAdd(&data->refs, -1) - 1 == 0)
            GMemory::Free(data);
    }
}

// From src/ThirdParty_Scaleform/0x009270F0_FUN_009270F0.cpp
// FUNCTION: 0x009270F0
void Holder::FUN_009270F0(void* p)
{
    target->FUN_009265F0(val, p);
}

// From src/ThirdParty_Scaleform/0x00927410_FUN_00927410.cpp
// FUNCTION: 0x00927410
void Owner::FUN_00927410() {
    Queue* p = &queue;
    if (*reinterpret_cast<unsigned char*>(p->current) >= 5)
        reinterpret_cast<Inner*>(p->current)->FUN_00983360();
    p->current -= 0x10;
    if (p->current < p->limit)
        p->FUN_00926290();
}
