#include <intrin.h>

float FUN_00920110(float);
class FUN_0094DBF0_owner { public: void SetValue(unsigned, const float*); };
class ScaleformObject { public: void FUN_0094DC30(unsigned, float*, unsigned short, unsigned char); };
class GFxMovieRoot {
public:
 char pad0[0x70]; float unk70, unk74, unk78, unk7C;
 char pad80[0x78]; FUN_0094DBF0_owner unkF8;
 char padF9[0x817]; unsigned unk910[42]; unsigned unk9B8;
 void FUN_009506F0(float, float, unsigned, unsigned);
};
// Transforms coordinates and updates button state for an input index.

namespace GMemory { void __stdcall Free(void*); }
struct Ref { int count; char flag; };
struct Obj;
struct Ops { void (__fastcall *first)(Obj*); void (__fastcall *second)(Obj*, int); };
struct Obj { void** vtable; int unk4; Ops* ops; char padC[0x18]; int unk24; };
struct State { char pad[0xab4]; char active; char padAB5[0xf]; Ref* ref; Obj* obj; };
// Processes the active object and releases an expired reference.

struct Vec { float x, y; };
struct Input { int unk0; float unk4, unk8; unsigned short unkC; unsigned char unkE; signed char unkF; };
struct Context {
 char pad0[0x18]; unsigned unk18, unk1C; float unk20, unk24; int unk28; unsigned char unk2C;
 void FUN_009516A0(Input* p);
};
// Updates flags and coordinates from the supplied record.

struct TransformNode;
struct TransformNode {
 virtual void v0();
 int unk4;
 struct {
  void (__fastcall *add)(TransformNode*);
  void (__fastcall *release)(TransformNode*, int);
 }* unk8;
};
struct Array { TransformNode** data; int size; };
void FUN_0094F180(TransformNode**, TransformNode**);
// The caller at 0x009527EF copies this one-byte predicate into the second
// argument. Its address is passed in ecx to the comparator at 0x00950B90.
// The predicate's class name is unknown, so retain an anonymous type.
extern struct { bool FUN_00950B90(TransformNode*, TransformNode*); } DAT_00C3FB00;
template<class Predicate> __forceinline bool less(Predicate& compare, TransformNode* a, TransformNode* b) { return compare.FUN_00950B90(a,b); }
__forceinline void swapinline(TransformNode** a, TransformNode** b) {
 if (*a) (*a)->unk8->add(*a);
 TransformNode* t=*a;
 if (*b) (*b)->unk8->add(*b);
 if (*a) (*a)->unk8->release(*a,0);
 *a=*b;
 if (t) t->unk8->add(t);
 if (*b) (*b)->unk8->release(*b,0);
 *b=t;
 if (t) t->unk8->release(t,0);
}
// Sorts an array of node pointers by their transformed bounds.

struct Object;
struct Allocator { void (__fastcall *unk0)(); void (__fastcall *unk4)(Object*, int); };
struct Object { int unk0, unk4; Allocator* unk8; };
struct Data { Object* unk0; int unk4[5]; short unk18; char unk1a; char unk1b; };
struct ScaleformContext {
 __declspec(noalias) void FUN_00952940(int, int, unsigned char*, Data*);
 __declspec(noalias) void FUN_009533A0(Data*);
 void FUN_00953480();
};
// Initializes data, passes it to a helper, then releases its object.

struct RefThing {
    int pad0[3];
    int refCount;
    void FUN_009802B0();
};
struct Header { int pad0; int count; };
struct Entry {
    int value;
    RefThing* object;
    int pad8;
};
struct Owner {
    Header* entries;
    void FUN_009536D0();
};

namespace GMemory { void __stdcall Free(void* ptr); }

// Releases occupied entries and frees the table.

struct FUN_00934A90_Target {
    void FUN_00934A90(unsigned value);
};
struct FUN_009539F0_Object {
    int unk0[2];
    FUN_00934A90_Target target;
    void FUN_009539F0(unsigned value);
};
// Forwards to the embedded object at +8, replacing zero with one.

// From src/ThirdParty_Scaleform/0x009506F0_FUN_009506F0.cpp
// FUNCTION: 0x009506F0
void GFxMovieRoot::FUN_009506F0(float x, float y, unsigned buttons, unsigned index) {
 float pos[2];
 pos[0] = FUN_00920110(unk70*x + unk78);
 pos[1] = FUN_00920110(unk74*y + unk7C);
 if (index < unk9B8) {
  unkF8.SetValue(index, pos);
  unsigned old = unk910[index*12];
  unsigned bit = 1;
  int count = 16;
  do {
   unsigned cur = bit & buttons;
   if (!cur || (old & bit)) {
    unsigned prev = bit & old;
    if (prev && !cur) ((ScaleformObject*)&unkF8)->FUN_0094DC30(index, pos, (unsigned short)prev, 0x80);
   } else ((ScaleformObject*)&unkF8)->FUN_0094DC30(index, pos, (unsigned short)cur, 0);
   bit *= 2;
  } while (--count);
 }
}

// From src/ThirdParty_Scaleform/0x00951270_FUN_00951270.cpp
// FUNCTION: 0x00951270
void __fastcall FUN_00951270(State* self) {
 if (self->active) {
  if (self->obj && !self->ref->flag) { Ref* r = self->ref; if (r && --r->count == 0) GMemory::Free(r); self->ref = 0; self->obj = 0; }
  Obj* p = self->obj;
  if (p) {
   p->ops->first(p); p->ops->first(p); p->ops->second(p, 0);
   if (p->unk24 && !((char (__thiscall *)(Obj*, int, int))p->vtable[50])(p, 0, 2)) { p->ops->second(p, 0); return; }
   p->ops->second(p, 0);
  }
 }
 self->active = 0;
}

// From src/ThirdParty_Scaleform/0x009516A0_FUN_009516A0.cpp
// FUNCTION: 0x009516A0
void Context::FUN_009516A0(Input* p) {
 unk2C |= 0x10;
 unsigned old = unk18;
 unsigned char flags = *(volatile unsigned char*)&unk2C;
 unk1C = old;
 unsigned short mask = p->unkC;
 if (mask) {
  if (!(p->unkF & 0x40) && (p->unkF & 0x80) != 0 && ( _ReadWriteBarrier(), p->unkC))
   unk18 = old & ~unsigned(mask);
  else unk18 = old | mask;
 }
 if ((int)p->unk4 == (int)unk20 && (int)p->unk8 == (int)unk24) flags &= ~8;
 else flags |= 8;
 unk2C = flags;
 volatile Vec v; v.x = p->unk4; v.y = p->unk8;
 unk20 = v.x; unk24 = v.y;
}

// From src/ThirdParty_Scaleform/0x00951CA0_FUN_00951CA0.cpp
// FUNCTION: 0x00951CA0 FUN_00951CA0
template<class Predicate> void FUN_00951CA0(Array* a, Predicate compare, int end) {
 if (!end) end=a->size;
 if (end < 2) return;
 int stack[80]; int* top=stack; int start=0; int i,j;
 for (;;) {
  if (end-start > 9) {
   FUN_0094F180(&a->data[start], &a->data[(end-start)/2+start]);
   i=start+1; j=end-1;
   if (less(compare,a->data[j],a->data[i])) FUN_0094F180(&a->data[j],&a->data[i]);
   if (less(compare,a->data[start],a->data[i])) FUN_0094F180(&a->data[start],&a->data[i]);
   if (less(compare,a->data[j],a->data[start])) FUN_0094F180(&a->data[j],&a->data[start]);
   for (;;) {
    do { ++i; } while (less(compare,a->data[i],a->data[start]));
    do { --j; } while (less(compare,a->data[start],a->data[j]));
    if (i>j) break;
    swapinline(&a->data[i],&a->data[j]);
   }
   FUN_0094F180(&a->data[start],&a->data[j]);
   if (j-start>end-i) { top[0]=start; top[1]=j; start=i; }
   else { top[0]=i; top[1]=end; end=j; }
   top+=2;
   continue;
  }
  j=start;
  for (i=start+1; i<end; j=i,++i) {
   while (less(compare,a->data[j+1],a->data[j])) {
    swapinline(&a->data[j+1],&a->data[j]);
    if (j==start) break;
    --j;
   }
  }
  if (top<=stack) break;
  top-=2; start=top[0]; end=top[1];
 }
}

void Instantiate(Array* a, int end) { FUN_00951CA0(a,DAT_00C3FB00,end); }

// From src/ThirdParty_Scaleform/0x00953480_FUN_00953480.cpp
// FUNCTION: 0x00953480
void ScaleformContext::FUN_00953480() {
    Data data;
    unsigned char flag;
    data.unk0 = 0;
    data.unk18 = 0;
    data.unk1b = 0;
    flag = 0x80;
    FUN_00952940(9, 5, &flag, &data);
    FUN_009533A0(&data);
    if (data.unk0) return data.unk0->unk8->unk4(data.unk0, 0);
}

// From src/ThirdParty_Scaleform/0x009536D0_FUN_009536D0.cpp
// FUNCTION: 0x009536D0
void Owner::FUN_009536D0() {
    if (entries != 0) {
        unsigned count = entries->count;
        for (unsigned i = 0; i <= count; ++i) {
            Entry* entry = (Entry*)((char*)entries + i * 12 + 8);
            if (entry->value != -2) {
                RefThing* object = entry->object;
                --object->refCount;
                if (object->refCount == 0)
                    object->FUN_009802B0();
                entry->value = -2;
            }
        }
        GMemory::Free(entries);
        entries = 0;
    }
}

// From src/ThirdParty_Scaleform/0x009539F0_FUN_009539F0.cpp
// FUNCTION: 0x009539F0
void FUN_009539F0_Object::FUN_009539F0(unsigned value)
{
    if (value < 1)
        value = 1;
    target.FUN_00934A90(value);
}
