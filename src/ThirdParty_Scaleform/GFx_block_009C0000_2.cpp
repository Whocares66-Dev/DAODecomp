#include <intrin.h>

class GASMouseCtorFunction {
public:
    int pad0[5];
    bool vfunction6();
};

// Forwards a 4-argument call to FUN_009C0300 on the object at this-0x34, wrapping the 4th argument's refcounted object.
struct RC { int pad[3]; int refCount; };
struct Holder { RC* rc; };
struct Arg4 { RC* FUN_0097DC20(); };
void FUN_009802B0_(RC*);
struct Target {
    void FUN_009C0300(int a, int b, int c, void* d, int e, int f);
};
struct Obj {
    void FUN_009802B0();
};
struct Rc2 { int pad[3]; int refCount; void FUN_009802B0(); };
struct Arg { struct Inner { char pad[0xc]; Rc2* p; }; Inner* FUN_0097DC20(); };

struct Self {
    void FUN_009C07A0(int a, int b, int d, Arg* c);
};

extern char DAT_00B51770[];
bool __fastcall FUN_009C0C00(int);
int __fastcall FUN_009C0C50(int);
struct DateValue { double FUN_00983A20(void*); };
struct DateData { char pad[0x48]; __int64 base; int ms; int year; int day; void FUN_009C0D50(); };
struct DateArg { int pad0[2]; int* date; int padC[3]; void* env; int count; bool FUN_00982E20(int); void FUN_00982E40(const char*, int, int); DateValue* FUN_00983430(unsigned); };
class GASDateProto { public: static void setYear(DateArg*); };

namespace GMemory { void __stdcall Free(void*); }
struct Ref { int count; char flag; };
struct Item;
struct Ops { void (__thiscall *acquire)(Item*); void (__fastcall *release)(Item*, int); };
struct Object;
struct ObjectOps { void* pad[20]; bool (__thiscall *check)(Object*, void*, void*, int); };
struct Object { ObjectOps* ops; };
struct Item { int pad[2]; Ops* ops; int unkC; Object object; };
struct Entry { Ref* ref; Item* item; };
struct Array { Entry* entries; unsigned size; };
class GASDate; class GASEnvironment;
template<class T, class E> class GASPrototype {
public:
 char pad[0x78]; Array* entries;
 bool FUN_009C32F0(void*, GASPrototype*);
};
// Searches the prototype entries for a matching object.

// From src/ThirdParty_Scaleform/0x009C0290_FUN_009C0290.cpp
// FUNCTION: 0x009C0290
bool GASMouseCtorFunction::vfunction6()
{
    return pad0[5] == 0;
}

// From src/ThirdParty_Scaleform/0x009C07A0_FUN_009C07A0.cpp
// FUNCTION: 0x009C07A0
void Self::FUN_009C07A0(int a, int b, int d, Arg* c)
{
    if (c) {
        Rc2* r = c->FUN_0097DC20()->p;
        r->refCount++;
        Rc2* local = r;
        ((Target*)((char*)this - 0x34))->FUN_009C0300(a, b, 0x60, &local, 0, d);
        if (--r->refCount == 0)
            r->FUN_009802B0();
        return;
    }
    ((Target*)((char*)this - 0x34))->FUN_009C0300(a, b, 0x60, 0, 0, d);
}

// From src/ThirdParty_Scaleform/0x009C15D0_GASDateProto_setYear.cpp
// FUNCTION: 0x009C15D0
void GASDateProto::setYear(DateArg* arg) {
 if (!arg->FUN_00982E20(0x22)) { arg->FUN_00982E40(DAT_00B51770, 0, 0); return; }
 DateData* date = arg->date ? (DateData*)(arg->date - 4) : 0;
 if (arg->count >= 1) {
  int year = (int)arg->FUN_00983430(0)->FUN_00983A20(arg->env);
  if ((unsigned)year <= 99) year += 1900;
  int day = date->day;
  if (day >= 60) { day -= FUN_009C0C00(date->year); day += FUN_009C0C00(year); _ReadWriteBarrier(); date->day = day; }
  __int64 base = (__int64)(FUN_009C0C50(year) + date->day) * 86400000 + date->ms;
  date->year = year;
  date->base = base;
  date->FUN_009C0D50();
 }
}

// From src/ThirdParty_Scaleform/0x009C32F0_FUN_009C32F0.cpp
// FUNCTION: 0x009C32F0
bool GASPrototype<GASDate,GASEnvironment>::FUN_009C32F0(void* a, GASPrototype* b) {
 if (this == b) return true;
 if (entries) {
  unsigned count = entries->size;
  for (unsigned i=0; i<count; ++i) {
   Entry* e = &entries->entries[i];
   if (e->item && !e->ref->flag) {
    Ref* ref = e->ref; if (ref && --ref->count == 0) GMemory::Free(ref);
    e->ref = 0; e->item = 0;
   }
   Item* p = e->item;
   if (p) {
    p->ops->acquire(p); p->ops->acquire(p); p->ops->release(p,0);
    if (p->object.ops->check(&p->object,a,b,1)) { p->ops->release(p,0); return true; }
    p->ops->release(p,0);
   }
  }
 }
 return false;
}
