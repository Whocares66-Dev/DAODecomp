
class GFxSprite {
public:    virtual void v0();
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
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual int v23();
    char pad4[0x1c4];
    unsigned char unk1C8;
    void FUN_00943160(int);
    bool FUN_00965320(GFxSprite*);
};
// Checks a flag and forwards a virtual result to the supplied object.

namespace GMemory {
void* __stdcall Alloc(unsigned int size);
void __stdcall Free(void* ptr);
}

struct Outer;
void __fastcall FUN_00964E90(Outer* self);

struct Outer {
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
    virtual void OnDataChanged();
    char pad[0x6a - 4];
    unsigned char flags;
    char pad2[0xa0 - 0x6b];
    unsigned int* data;
    void SetData(const unsigned int* p);
};

// Sets or clears an optional 16-byte block at +0xA0, notifying via virtual slot 0x3c when presence changes.

typedef unsigned int size_t;
inline void* operator new(size_t, void* p, int) throw() { return p; }
struct ScaleformStringRef; struct RefHolder; struct Object; struct Source; struct Key; struct Arg; struct Item; struct Env; struct Obj;
bool __cdecl FUN_0097BA20(ScaleformStringRef*, RefHolder*);
namespace GMemory { void* __stdcall Alloc(unsigned); }
struct RefObj { char pad[12]; int refs; void FUN_009802B0(); };
struct RefCountedStringManager { int* FUN_0091FA10(int*, const char*); };
struct GASValue { void FUN_0091F9A0(int*); void FUN_00984200(Object*); void FUN_00983EA0(Item*); };
struct FUN_009808A0_Class;
struct FUN_00929AF0_Class { bool Equal(ScaleformStringRef*, int); };
struct Context { char pad[0xe8]; FUN_00929AF0_Class equal; char pad2[0x290-0xe8-sizeof(FUN_00929AF0_Class)]; Object* obj; };
struct Arg { Context* context; unsigned char flag; };
struct Collection { Item* FUN_009DACB0(Arg*, ScaleformStringRef*); };
struct Interface {
 virtual void v0();
 virtual void v1();
 virtual void v2();
 virtual void v3();
 virtual void v4();
 virtual void v5();
 virtual bool v6(void*, ScaleformStringRef*, GASValue*);
 virtual void v7();
 virtual void v8();
 virtual void v9();
 virtual void v10();
 virtual void v11();
 virtual void v12();
 virtual bool v13(void*, ScaleformStringRef*, GASValue*);
};
struct Delegate { char pad[16]; Interface iface; };
struct GASTransformObject; struct RefVtable { void* first; void (__fastcall *release)(GASTransformObject*, int); };
struct GASTransformObject { int a,b; union { int c; RefVtable* vt; }; GASTransformObject(Env*, Obj*) throw(); };
struct GFxASCharacter {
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
 virtual void v18();
 virtual void v19();
 virtual void v20();
 virtual void v21();
 virtual void v22();
 virtual RefCountedStringManager* v23() throw();
 virtual void v24();
 virtual void v25();
 virtual void v26();
 virtual void v27();
 virtual void v28();
 virtual void v29();
 virtual void v30();
 virtual void v31();
 virtual void v32();
 virtual void v33();
 virtual void v34();
 virtual void v35();
 virtual void v36();
 virtual void v37();
 virtual void v38();
 virtual void v39();
 virtual void v40();
 virtual void v41();
 virtual void v42();
 virtual void v43();
 virtual void v44();
 virtual void v45();
 virtual void v46();
 virtual void v47();
 virtual void v48();
 virtual void v49();
 virtual void v50();
 virtual void v51();
 virtual void v52();
 virtual void v53();
 virtual void v54();
 virtual void v55();
 virtual void v56();
 virtual void v57();
 virtual void v58();
 virtual void v59();
 virtual void v60();
 virtual bool v61(int, GASValue*, int);
 char pad4[0x70-4]; Delegate* delegate70; char pad74[0xa4-0x74]; Collection collection; char pada5[0x13c-0xa4-sizeof(Collection)]; Arg arg; char pad144[0x1a8-0x144]; int unk1A8; char pad1ac[4]; Delegate* delegate1B0;
 int FUN_0097ED00(const ScaleformStringRef&);
 bool FUN_00966320(void*, void*, ScaleformStringRef*, GASValue*);
};
// Resolves a character property through its delegates and lookup tables.

struct Callbacks { void (__fastcall *first)(void*); void (__fastcall *second)(void*, int); };
struct State {
 int unk0; int unk04; int pad08[3]; int unk14;
 __forceinline int Count() const { return ((unk0-unk04)>>4)+(unk14<<5)-32; }
};
struct Object {
 int pad0[2]; Callbacks* unk08; int pad0c[24]; int unk6c; int pad70[21]; int unkc4; int unkc8; State unkcc;
 unsigned char FUN_00967F10(int, int, int);
};
extern unsigned char __cdecl FUN_0093DDF0(int, int, int*, int*, int, int);
// Forwards arguments and calculated state to the helper, with callbacks around the call.

// From src/ThirdParty_Scaleform/0x00965320_FUN_00965320.cpp
// FUNCTION: 0x00965320
bool GFxSprite::FUN_00965320(GFxSprite* p) {
    if (!(unk1C8 & 4)) {
    p->FUN_00943160(v23());
    return true;
    }
    return false;
}

// From src/ThirdParty_Scaleform/0x00965500_FUN_00965500.cpp
// FUNCTION: 0x00965500
void Outer::SetData(const unsigned int* p)
{
    unsigned int* old = data;
    bool changed = (p != 0) != (old != 0);
    if (p == 0) {
        GMemory::Free(old);
        flags &= 0xfe;
        data = 0;
    } else {
        if (old == 0) {
            data = (unsigned int*)GMemory::Alloc(0x10);
        }
        unsigned int* d = data;
        d[0] = p[0];
        d[1] = p[1];
        d[2] = p[2];
        d[3] = p[3];
        flags |= 1;
    }
    if (changed)
        OnDataChanged();
    FUN_00964E90(this);
}

// From src/ThirdParty_Scaleform/0x00966320_FUN_00966320.cpp
// FUNCTION: 0x00966320
bool GFxASCharacter::FUN_00966320(void* p1, void* p2, ScaleformStringRef* key, GASValue* result) {
 if (FUN_0097BA20(key, 0)) {
  int id = FUN_0097ED00(*key);
  if (v61(id, result, 0)) return true;
  switch (id) {
  case 0x23: {
   GASTransformObject* mem = (GASTransformObject*)GMemory::Alloc(0x48);
   GASTransformObject* obj;
   if (mem) { mem->b=0x56471e89; mem->c=0x9fe1234a; obj = new(mem, 0) GASTransformObject((Env*)v23(), (Obj*)this); } else obj = 0;
   result->FUN_00984200((Object*)obj);
   if (obj) obj->vt->release(obj, 0);
   return true;
  }
  case 0x68: if (unk1A8 >= 0) {
   int* str = v23()->FUN_0091FA10((int*)&p1, "WIN 8,0,0,0");
   result->FUN_0091F9A0(str);
   RefObj* ref = (RefObj*)p1; if (--ref->refs == 0) ref->FUN_009802B0();
   return true;
  }
  }
 }
 Delegate* current = delegate1B0;
 if (current) {
  if (p1 && current->iface.v6(p1,key,result)) return true;
  if (p2 && delegate1B0->iface.v13(p2,key,result)) return true;
 } else {
  Delegate* d = delegate70;
  if (d && p1 && d->iface.v6(p1,key,result)) return true;
  if (d && p2 && d->iface.v13(p2,key,result)) return true;
 }
 Item* item = collection.FUN_009DACB0(&arg,key);
 if (item) { result->FUN_00983EA0(item); return true; }
 Context* context = arg.context;
 *(bool*)&p1 = arg.flag > 6;
 if (context->equal.Equal(key, *(int*)&p1)) { result->FUN_00984200(arg.context->obj); return true; }
 return false;
}

// From src/ThirdParty_Scaleform/0x00967F10_FUN_00967F10.cpp
// FUNCTION: 0x00967F10
unsigned char Object::FUN_00967F10(int a, int b, int c) {
 int* p;
 if (this) { unk08->first(this); p = &unk6c; } else { p = 0; }
 int count = unkcc.Count();
 unsigned char result = FUN_0093DDF0(a,b,p,&unkc4,c,count);
 if (this) unk08->second(this,0);
 return result;
}
