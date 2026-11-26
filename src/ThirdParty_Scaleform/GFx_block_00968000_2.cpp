#include <intrin.h>
#include <string.h>

struct Event { int type; int unk4; short unk8; char unkA, unkB, unkC, unkD; };
struct GFxSprite {
 virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
 virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
 virtual void v08(); virtual void v09(); virtual void v0A(); virtual void v0B();
 virtual void v0C(); virtual void v0D(); virtual void v0E(); virtual void v0F();
 virtual char* vfunction17();
 virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
 virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
 virtual void v19(); virtual void v1A(); virtual void v1B(); virtual void v1C();
 virtual void v1D(); virtual void v1E(); virtual void v1F(); virtual void v20();
 virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
 virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
 virtual void v29(); virtual void v2A(); virtual void v2B(); virtual void v2C();
 virtual void v2D(); virtual void v2E(); virtual void v2F(); virtual void v30();
 virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
 virtual void v35(); virtual void v36(); virtual void OnButtonEvent(Event*);
 bool FUN_00967F80();
 void FUN_009681B0();
};
// Sends a button event when the sprite is eligible and its state permits it.

struct Value {
 unsigned char type; int pad[3];
 bool FUN_00982F20(void*);
 void FUN_00983360();
};
struct Context { char pad[0x78]; void* unk78; };
struct Interface {
 virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0C(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1C(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2C(); virtual void f30();
 virtual bool f34(void*, void*, Value*);
};
struct ScaleformThing {
 virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0C(); virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1C(); virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2C(); virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3C(); virtual void f40(); virtual void f44(); virtual void f48(); virtual void f4C(); virtual void f50(); virtual void f54(); virtual Context* f58();
 char pad04[0x68]; Interface unk6C;
 bool FUN_00967F80(); int FUN_00968290();
};
// Tests a value obtained from the sprite's interface against its context.

struct Object {
    void First(int value);
    void Second(int value);
    void FUN_00969210(int value);
};

// Forwards to the object stored at +0x1B4.

namespace GMemory {
    void* __stdcall Alloc(unsigned size);
}

struct GASEnv {
    unsigned* unk0;
};

struct GASCFunctionObject {
    unsigned unk0, unk4, unk8;
    int padC[10];

    __forceinline void* operator new(unsigned size) {
        GASCFunctionObject* object = static_cast<GASCFunctionObject*>(GMemory::Alloc(size));
        if (object) {
            object->unk4 = 0x56471e89;
            object->unk8 = 0x9fe1234a;
        }
        return object;
    }

    GASCFunctionObject(GASEnv*, int, int*) throw();
};

struct RefObj {
    int unk0, unk4, unk8, refCount;
    void FUN_009802B0();
};

RefObj* __fastcall FUN_00980310(unsigned**, void*, const char*, int, unsigned);
typedef RefObj* (__thiscall *InternString)(unsigned**, const char*, int, unsigned);

struct State {
    GASCFunctionObject* function;
    void* unk4;
    unsigned char unk8;
    void FUN_00980BD0(GASCFunctionObject*, unsigned char);
};

void __fastcall FUN_00980BF0(State*);

struct GASValue {
    unsigned char type;
    int pad4[3];
    void FUN_00983360();
    void* FUN_00982C80(State*);
};

struct GASMovieClipObject {
    bool vfunction13(GASEnv*, RefObj**, GASValue*, unsigned char*);
};

struct Pair {
    const char* name;
    int* fn;
};

// Registers each named native function on the movie clip until the table's null terminator.

struct Object;
struct FUN_00980C80_owner { void FUN_00980C80(Object*, bool); };
struct Entry { unsigned key; int unk4; unsigned char type; char pad[3]; FUN_00980C80_owner value; char rest[8]; };
struct Table { unsigned unk0; unsigned last; Entry entries[1]; };
struct Iterator {
 Table** table;
 unsigned index;
 __forceinline Iterator(Table** t, unsigned i) : table(t), index(i) {}
 __forceinline bool IsEnd() const { return !table || !*table || index > (*table)->last; }
 __forceinline void Next() {
  Table* t = *table;
  unsigned last = t->last;
  if (index <= last && ++index <= last) {
   do { if (t->entries[index].key != ~1u) break; ++index; } while(index <= last);
  }
 }
};
struct Container {
 int pad[6]; Table* table;
 __forceinline Iterator Begin() {
  Table* t = table;
  if (!t) return Iterator(0, 0);
  unsigned last = t->last;
  unsigned i = 0;
  Entry* e = t->entries;
  do { if(e->key != ~1u) break; ++i; ++e; } while(i <= last);
  return Iterator(&table, i);
 }
};
// Clears the values of entries whose types require cleanup.

namespace GMemory { void* __stdcall Alloc(unsigned); void* __stdcall Realloc(void*, unsigned); }
template<class T> struct GArrayDataBase { T* Data; unsigned Size; union { unsigned Capacity; struct { unsigned low:30; unsigned flags:2; }; }; void Resize(unsigned); };
__forceinline void reserve(GArrayDataBase<void*>* a) {
    unsigned cap = a->Capacity;
    unsigned flags = a->flags;
    if (flags == 0 || ((unsigned char)(flags >> 1) & 1) == 0 || (cap & 0x3fffffff) <= 15) {
        a->Capacity = (cap & 0xc000000f) | 15;
        if (a->Data) a->Data = (void**)GMemory::Realloc(a->Data, 0x3c);
        else { a->Data = (void**)GMemory::Alloc(0x3c); memset(a->Data, 0, 0x3c); flags = a->flags; }
    }
}
// Initializes a pointer array and allocates its first block.

struct ResourceDetails { int pad0[15]; float value; };
struct GFxResourceData { int pad0[7]; ResourceDetails* field1c; };
struct GFxSpriteDef { int pad0[4]; GFxResourceData* resource; float vfunction18(); };

// From src/ThirdParty_Scaleform/0x009681B0_FUN_009681B0.cpp
// FUNCTION: 0x009681B0
void GFxSprite::FUN_009681B0() {
 if (FUN_00967F80()) {
  char* p = vfunction17() + 0xae6;
  _ReadWriteBarrier();
  if (*p != 1) {
   Event e;
   e.unk4 = 0; e.unk8 = 0; e.unkA = 0; e.unkC = 0; e.unkD = 0;
   e.type = 0x2000; e.unkB = -1;
   OnButtonEvent(&e);
  }
 }
}

// From src/ThirdParty_Scaleform/0x00968290_FUN_00968290.cpp
// FUNCTION: 0x00968290
int ScaleformThing::FUN_00968290() {
 if (FUN_00967F80()) {
 Context* context = f58();
 Value value; value.type = 0;
 void** slot = &context->unk78;
 void* field = *slot;
 if (unk6C.f34(slot, (char*)field + 0x1d4, &value) && !value.FUN_00982F20(context)) {
  if (value.type >= 5) value.FUN_00983360();
  return 0;
 }
 if (value.type >= 5) value.FUN_00983360();
 return 1;
 }
 return 0;
}

// From src/ThirdParty_Scaleform/0x00969210_FUN_00969210.cpp
// FUNCTION: 0x00969210
void Object::FUN_00969210(int value)
{
    First(1);
    ((Object*)*(int*)((char*)this + 0x1B4))->Second(value);
}

// From src/ThirdParty_Scaleform/0x0096A330_FUN_0096A330.cpp
// FUNCTION: 0x0096A330
void __fastcall FUN_0096A330(char* self, void*, GASEnv* env, Pair* table, int arg) {
    int i = 0;
    if (table[i].name) {
        GASEnv* environment = env;
        do {
            unsigned char flags = 1;
            GASCFunctionObject* function = new GASCFunctionObject(environment, arg, table[i].fn);
            State state;
            state.FUN_00980BD0(function, 0);
            GASValue value;
            value.FUN_00982C80(&state);

            const char* name = table[i].name;
            unsigned** context = (unsigned**)((char*)environment->unk0 + 0x10);
            RefObj* entry = ((InternString)FUN_00980310)(
                (unsigned**)((char*)context + 0x22c), name, strlen(name), 0);
            ++entry->refCount;
            ((GASMovieClipObject*)(self + 0x10))->vfunction13(environment, &entry, &value, &flags);

            RefObj* ref = entry;
            --ref->refCount;
            if (ref->refCount == 0)
                ref->FUN_009802B0();
            if (value.type >= 5)
                value.FUN_00983360();
            FUN_00980BF0(&state);
            ++i;
        } while (table[i].name);
    }
}

// From src/ThirdParty_Scaleform/0x0096B120_FUN_0096B120.cpp
// FUNCTION: 0x0096B120
void __fastcall FUN_0096B120(Container* self) {
 for(Iterator it = self->Begin(); !it.IsEnd(); it.Next()) {
  unsigned char* type = &(*it.table)->entries[it.index].type;
  if (*type == 8 || *type == 11)
   ((FUN_00980C80_owner*)(type + 4))->FUN_00980C80(0, false);
 }
}

// From src/ThirdParty_Scaleform/0x0096B4F0_FUN_0096B4F0.cpp
// FUNCTION: 0x0096B4F0
unsigned* __fastcall FUN_0096B4F0(unsigned* p) {
    GArrayDataBase<void*>* a = (GArrayDataBase<void*>*)(p + 4);
    a->Data = 0; a->Size = 0; a->Capacity = 0; p[7] = 0;
    unsigned* block = (unsigned*)GMemory::Alloc(0x84);
    reserve(a);
    unsigned size = a->Size + 1;
    a->Resize(size);
    a->Data[size - 1] = block;
    p[1] = (unsigned)block; p[2] = (unsigned)(block + 32); p[0] = (unsigned)block; p[3] = (unsigned)block;
    if (block) *block = 0;
    return p;
}

// From src/ThirdParty_Scaleform/0x0096BE50_FUN_0096BE50.cpp
// FUNCTION: 0x0096BE50
float GFxSpriteDef::vfunction18() { return resource->field1c->value; }
