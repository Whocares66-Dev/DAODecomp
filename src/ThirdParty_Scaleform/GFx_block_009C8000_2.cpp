
struct State;
void __fastcall FUN_00980BF0(State*);
struct GASValue {
    unsigned char type; unsigned char pad1; unsigned short pad2; int pad4, pad8, padC;
    GASValue* FUN_00983020(GASValue*, unsigned int);
    void FUN_00980E50(GASValue*);
    void FUN_00983360();
};
struct GASObject { void vfunction13(void*, void*, GASValue*, void*); };
union Arg { GASValue* value; unsigned char type; };
// Copies a value and invokes the object operation with a temporary value.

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
class GASColorTransformObject; class GASEnvironment;
template<class T, class E> class GASPrototype {
public:
 char pad[0x68]; Array* entries;
 bool FUN_009C8D30(void*, GASPrototype*);
};
// Searches the prototype entries for a matching object.

class GASColorTransformObject {
public:
    GASColorTransformObject(int arg);
};
inline void* operator new(unsigned int, void* p) { return p; }
namespace GMemory { void* __stdcall Alloc(unsigned int size); }
class GASColorTransformCtorFunction {
public:
    GASColorTransformObject* vfunction13(int arg);
};

struct RefObj { char* unk0; int pad[2]; int unkC; void FUN_009802B0(); };
struct Owner { RefObj* p; void FUN_009807E0(const char*);  };
struct Value { unsigned char type; char pad[3]; RefObj* value; };
void __fastcall FUN_00983360(Value*);
struct Ime;
struct ImeVtable { void* pad[2]; const char* (__thiscall *getConversionMode)(Ime*); };
struct ImeRelease { void* unused; void (__fastcall *release)(Ime*, int); };
struct Ime { ImeVtable* vtable; int unk4; ImeRelease* unk8; };
struct State { virtual void f0(); virtual void f1(); virtual void f2(); virtual Ime* get(int); };
struct Context { int pad[4]; State state; };
Context* __fastcall FUN_00930D10(char*);
struct StringManager { RefObj* FUN_00980310(const char*, int, int); };
struct Environment { char pad[0x23c]; StringManager strings; };
struct Movie { char pad[0x78]; Environment* env; };
struct Args { int unk0; Value* result; int pad[4]; Movie* context; };
__forceinline RefObj* makeString(Environment* e, const char* t) { return (e->strings).FUN_00980310(t, 7, 0); }
class GASImeCtorFunction { public: static void getConversionMode(Args*); };

namespace GMemory { void __stdcall Free(void* ptr); }
struct RefThing {
    int pad[3];
    int* unkC;
    int* FUN_00419080();
};
struct Counted {
    int pad[3];
    int refCount;
};
struct Base980 {
    int unk0, unk4, unk8;
    void FUN_00980BA0(void* object, unsigned char flags);
};
struct Obj9CBEE0 : Base980 {
    int* counter;       // 0xC
    RefThing* source;   // 0x10
    int unk14, unk18;
    Counted* held;      // 0x1C
    int arr20[3];
    int unk2C;
    float unk30;
    int unk34, unk38;
    char flag3C, flag3D;
    Obj9CBEE0(RefThing* src, Counted** h);
};

// Initialises the object from a reference-counted source and a counted pointer.

// From src/ThirdParty_Scaleform/0x009C82E0_FUN_009C82E0.cpp
// FUNCTION: 0x009C82E0
bool __fastcall FUN_009C82E0(char* self, void*, int** context, Arg arg)
{
    GASValue temp;
    ((GASValue*)(self + 0x50))->FUN_00980E50(arg.value->FUN_00983020(&temp, 0));
    FUN_00980BF0((State*)&temp);
    arg.type = 3;
    temp.type = 10;
    ((GASObject*)(self + 0x10))->vfunction13(context, (char*)*context + 0x124, &temp, &arg);
    if (temp.type >= 5) temp.FUN_00983360();
    return true;
}

// From src/ThirdParty_Scaleform/0x009C8D30_FUN_009C8D30.cpp
// FUNCTION: 0x009C8D30
bool GASPrototype<GASColorTransformObject,GASEnvironment>::FUN_009C8D30(void* a, GASPrototype* b) {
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

// From src/ThirdParty_Scaleform/0x009C8FC0_FUN_009C8FC0.cpp
// FUNCTION: 0x009C8FC0
GASColorTransformObject* GASColorTransformCtorFunction::vfunction13(int arg)
{
    GASColorTransformObject* p = (GASColorTransformObject*)GMemory::Alloc(0x50);
    if (p) {
        *(unsigned int*)((char*)p + 4) = 0x56471e89;
        *(unsigned int*)((char*)p + 8) = 0x9fe1234a;
        return new (p) GASColorTransformObject(arg);
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x009CAC90_GASImeCtorFunction_getConversionMode.cpp
// FUNCTION: 0x009CAC90
void GASImeCtorFunction::getConversionMode(Args* args) {
 if (args->context) {
  Context* context = FUN_00930D10((char*)args->context);
  State* state = &context->state;
  Ime* ime = state->get(0x1a);
  Owner s; s.p = makeString(args->context->env, "UNKNOWN"); ++s.p->unkC;
  if (ime) s.FUN_009807E0(ime->vtable->getConversionMode(ime));
  Value* result = args->result;
  if (result->type >= 5) FUN_00983360(result);
  result->type = 5; result->value = s.p; ++s.p->unkC;
  RefObj* q = s.p; if (--q->unkC == 0) q->FUN_009802B0();
  if (ime) ime->unk8->release(ime, 0);
 }
}

// From src/ThirdParty_Scaleform/0x009CB2C0_FUN_009CB2C0.cpp
// FUNCTION: 0x009CB2C0
bool __fastcall FUN_009CB2C0(char* self, void*, int** context, Arg arg)
{
    GASValue temp;
    ((GASValue*)(self + 0x30))->FUN_00980E50(arg.value->FUN_00983020(&temp, 0));
    FUN_00980BF0((State*)&temp);
    arg.type = 3;
    temp.type = 10;
    ((GASObject*)(self + 0x10))->vfunction13(context, (char*)*context + 0x124, &temp, &arg);
    if (temp.type >= 5) temp.FUN_00983360();
    return true;
}

// From src/ThirdParty_Scaleform/0x009CBEE0_FUN_009CBEE0.cpp
// FUNCTION: 0x009CBEE0
Obj9CBEE0::Obj9CBEE0(RefThing* src, Counted** h)
{
    FUN_00980BA0(0, 0);
    counter = 0;
    source = src;
    if (src) {
        int* c = src->FUN_00419080();
        int* old = counter;
        if (old && --*old == 0)
            GMemory::Free(old);
        counter = c;
    } else {
        counter = 0;
    }
    unk14 = 0;
    unk18 = 0;
    Counted* p = *h;
    held = p;
    ++p->refCount;
    for (int i = 0; i < 3; ++i)
        arr20[i] = 0;
    unk30 = 0.0f;
    unk2C = 0;
    unk34 = 0;
    unk38 = 0;
    flag3D = 0;
    flag3C = 1;
}
