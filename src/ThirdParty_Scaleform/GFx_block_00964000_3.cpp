
struct InnerCall { void FUN_009dad90(int* data); };
struct Outer {
    char pad[0xa4];
    InnerCall call;
    void FUN_00964e90();
    void FUN_00965050(int* data);
};

class GFxMovieRoot { public: void DoActions(); };
class GFxSprite {
public:
    virtual void vfunction0();
    virtual void vfunction1();
    virtual void vfunction2();
    virtual void vfunction3();
    virtual void vfunction4();
    virtual void vfunction5();
    virtual void vfunction6();
    virtual void vfunction7();
    virtual void vfunction8();
    virtual void vfunction9();
    virtual void vfunction10();
    virtual void vfunction11();
    virtual void vfunction12();
    virtual void vfunction13();
    virtual void vfunction14();
    virtual void vfunction15();
    virtual GFxMovieRoot* vfunction17();
    virtual void slot17();
    virtual void vfunction18();
    virtual void vfunction19();
    virtual void vfunction20();
    virtual void vfunction21();
    virtual void vfunction22();
    virtual void vfunction23();
    virtual void vfunction24();
    virtual void vfunction25();
    virtual void vfunction26();
    virtual void vfunction27();
    virtual void vfunction28();
    virtual void vfunction29();
    virtual void vfunction30();
    virtual void vfunction31();
    virtual void vfunction32();
    virtual void vfunction33();
    virtual void vfunction34();
    virtual void vfunction35();
    virtual void vfunction36();
    virtual void vfunction37();
    virtual void vfunction38();
    virtual void vfunction39();
    virtual void vfunction40();
    virtual void vfunction41();
    virtual void vfunction42();
    virtual void vfunction43();
    virtual void vfunction44();
    virtual void vfunction45();
    virtual void vfunction46();
    virtual void vfunction47();
    virtual void vfunction48();
    virtual void vfunction49();
    virtual void vfunction50();
    virtual void vfunction51();
    virtual void vfunction52();
    virtual void vfunction53();
    virtual void vfunction54();
    virtual void vfunction55();
    virtual void vfunction56();
    virtual void vfunction57();
    virtual void vfunction58();
    virtual void vfunction59();
    virtual void vfunction60();
    virtual void vfunction61();
    virtual void vfunction62();
    bool FUN_00965140(int, void*);
    virtual bool vfunction64(int, void*);
};
void __fastcall FUN_00964E90(GFxSprite* self);
// Invokes an object's virtual operation and processes pending movie actions on success.

namespace GMemory { void* __stdcall Alloc(unsigned); }
void* operator new(unsigned, void* p) { return p; }
struct Ref { int unk0; int unk4; int unk8; int refs; void FUN_009802B0(); };
struct Result { Ref* object; int unk4; int unk8; int unkC; unsigned char unk10; Result* Init(int**); };
struct ScaleformObject { char pad0[0x13c]; int* unk13C; char pad140[0x84]; Result* unk1C4; void FUN_00965C90(Ref* p); };
// Assigns a reference and updates the result's cached value.

struct InterfaceLayout { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual unsigned f9(); };
struct Container;
struct Outer;
struct ObjectLayout { char pad0[0x98]; InterfaceLayout* unk98; char pad9c[8]; char unka4[0x10]; unsigned unkb4; char padb8[0x110]; unsigned char unk1c8; };
int __fastcall FUN_00965D30(ObjectLayout*);
void __fastcall FUN_009DAE20(Container*);
void __fastcall FUN_00964E90(Outer*);
// Advances the current index, wrapping and marking entries when it reaches the end.

struct GASObject;
struct GASObjectVTable { void (__thiscall *AddRef)(GASObject*); };
struct GASObject { int unk0; int unk4; GASObjectVTable* unk8; };
class MemberVisitor {
public:
    virtual void Visit();
    GASObject* unk4;
    void* unk8;
    MemberVisitor(void*, GASObject*);
};
// Initializes the visitor and retains its object when present.

// Forwards a printf-style message (flags 0x10) to the log object returned by slot 0x8c of the primary object.
struct LogSink {
    virtual void v0();
    virtual void Message(int flags, const char* fmt, void* args);
};
struct Owner {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34();
    virtual LogSink* GetLog();
};
struct Holder { char pad[0x10]; };

typedef struct { void *unk0; bool (__thiscall *unk4)(void *); } VTable1;
typedef struct { VTable1 *vtable; } Object1;
typedef struct { void *unk0; void (__thiscall *unk4)(void *, int, int, int *); } VTable2;
typedef struct { VTable2 *vtable; } Object2;
typedef struct { void *unk[35]; Object2 *(__thiscall *unk8C)(void *); } VTable3;
typedef struct { VTable3 *vtable; } Object3;
// Checks the embedded interface and forwards an operation to the returned object.

struct FUN_00965DE0_Context;
struct Callback {
 virtual void f0(); virtual void f1();
 virtual void invoke(FUN_00965DE0_Context*, int);
 virtual void other(FUN_00965DE0_Context*);
 virtual void f4(); virtual bool test();
};
struct Collection { Callback** items; unsigned count; };
struct Provider {
 virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
 virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9();
 virtual void get(Collection*, unsigned);
};
struct Hooks { void (__fastcall *begin)(FUN_00965DE0_Context*); void (__fastcall *end)(FUN_00965DE0_Context*, int); };
struct FUN_00965DE0_Context {
 int pad0[2]; Hooks* hooks; int padC[35]; Provider* provider;
 void FUN_00965DE0(int);
 void FUN_00966FD0(unsigned, bool, bool, int);
};
int __fastcall FUN_00965D30(FUN_00965DE0_Context*);
// Dispatches callbacks for an index, optionally filtering them.

struct Holder;
void FUN_00966E90(Holder*, const char*, ...);
class MovieImpl;
class MovieImpl {
public:
 virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0C();
 virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1C();
 virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2C();
 virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3C();
 virtual void f40(); virtual void f44(); virtual void f48(); virtual void f4C();
 virtual void f50(); virtual void f54(); virtual void f58(); virtual void f5C();
 virtual void f60(); virtual void f64(); virtual void f68(); virtual void f6C();
 virtual void f70(); virtual void f74(); virtual void f78(); virtual void f7C();
 virtual void f80(); virtual void f84(); virtual void f88(); virtual void f8C();
 virtual void f90(); virtual void f94(); virtual void f98(); virtual void f9C();
 virtual void fA0(); virtual void fA4(); virtual void fA8(); virtual void fAC();
 virtual void fB0(); virtual void fB4(); virtual void fB8(); virtual void fBC();
 virtual void fC0(); virtual void fC4(); virtual void fC8(); virtual void fCC();
 virtual void fD0(); virtual void fD4(); virtual void fD8(); virtual void fDC();
 virtual void fE0(); virtual void fE4(); virtual void fE8(); virtual void fEC();
 virtual void fF0(); virtual void fF4(); virtual void fF8(); virtual void fFC();
 virtual void f100(); virtual void f104(); virtual void f108(int);
 char pad04[0x94]; struct {
public:
 virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0C();
 virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1C();
 virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2C();
 virtual bool f30(const char*, int*, int);
} *lookup;

 bool GotoLabeledFrame(const char* label, int offset);
};
// Resolves a label and advances to the corresponding frame, or logs an error.

struct ScaleformThing { int pad0[28]; ScaleformThing* unk70; int pad74[6]; volatile unsigned char flags8C; char pad8D[0x1a8-0x8d]; int unk1A8; int pad1AC; ScaleformThing* unk1B0; bool FUN_00967F80(); bool FUN_00966E00(); };
// Checks the flag and forwards to the selected object when available.

// From src/ThirdParty_Scaleform/0x00965050_FUN_00965050.cpp
// FUNCTION: 0x00965050
void Outer::FUN_00965050(int* data) {
    call.FUN_009dad90(data);
    FUN_00964e90();
}

// From src/ThirdParty_Scaleform/0x00965140_FUN_00965140.cpp
// FUNCTION: 0x00965140
bool GFxSprite::FUN_00965140(int arg, void* object)
{
    if (!vfunction64(arg, object)) return false;
    typedef void (__thiscall *Method)(void*);
    (*(Method**)object)[28](object);
    vfunction17()->DoActions();
    FUN_00964E90(this);
    return true;
}

// From src/ThirdParty_Scaleform/0x00965C90_FUN_00965C90.cpp
// FUNCTION: 0x00965C90
void ScaleformObject::FUN_00965C90(Ref* p) {
 if (!unk1C4) { void* mem = GMemory::Alloc(0x14); unk1C4 = mem ? ((Result*)mem)->Init(&unk13C) : 0; }
 Result* r = unk1C4;
 ++p->refs;
 Ref* old = r->object;
 if (--old->refs == 0) old->FUN_009802B0();
 r->object = p;
 unk1C4->unk10 |= 1;
 unk1C4->unk8 = unk1C4->object->unk0;
 if (--p->refs == 0) p->FUN_009802B0();
}

// From src/ThirdParty_Scaleform/0x00965D60_FUN_00965D60.cpp
// FUNCTION: 0x00965D60
void __fastcall FUN_00965D60(ObjectLayout* self) {
    ++self->unkb4;
    unsigned a = FUN_00965D30(self);
    unsigned b = self->unk98->f9();
    if (a < b && self->unkb4 >= a) {
        self->unkb4 = a > 0 ? a - 1 : 0;
    } else if (self->unkb4 >= b) {
        self->unk1c8 |= 2;
        self->unkb4 = 0;
        if (b > 1) {
            FUN_009DAE20((Container*)self->unka4);
            FUN_00964E90((Outer*)self);
        }
    }
}

// From src/ThirdParty_Scaleform/0x00966DB0_FUN_00966DB0.cpp
// FUNCTION: 0x00966DB0
MemberVisitor::MemberVisitor(void* context, GASObject* object) {
    if (object) object->unk8->AddRef(object);
    unk4 = object;
    unk8 = context;
}

// From src/ThirdParty_Scaleform/0x00966E50_FUN_00966E50.cpp
// FUNCTION: 0x00966E50
void FUN_00966E50(Holder* h, const char* fmt, ...)
{
    Owner* o = h ? (Owner*)((char*)h - 0x10) : 0;
    LogSink* s = o->GetLog();
    if (s)
        s->Message(0x10, fmt, (char*)&fmt + 4);
}

// From src/ThirdParty_Scaleform/0x00966ED0_FUN_00966ED0.cpp
// FUNCTION: 0x00966ED0
void FUN_00966ED0(Object1 *p, int arg, int value)
{
    Object3 *obj = p ? (Object3 *)((char *)p - 16) : 0;
    Object1 *a = (Object1 *)((char *)obj + 16);
    Object3 *b = a ? (Object3 *)((char *)a - 16) : 0;
    Object1 *c = (Object1 *)((char *)b + 16);
    if (c->vtable->unk4(c)) {
        Object2 *d = obj->vtable->unk8C(obj);
        if (d) d->vtable->unk4(d, 32, arg, &value);
    }
}

// From src/ThirdParty_Scaleform/0x00966FD0_FUN_00966FD0.cpp
// FUNCTION: 0x00966FD0
void FUN_00965DE0_Context::FUN_00966FD0(unsigned index, bool mode, bool filter, int value) {
 if (this) hooks->begin(this);
 if (index >= (unsigned)FUN_00965D30(this)) {
  if (this) hooks->end(this, 0);
  return;
 }
 {
  FUN_00965DE0(index);
  Collection list;
  provider->get(&list, index);
  for (unsigned i=0; i<list.count; ++i) {
   Callback* cb = list.items[i];
   if (!filter || !cb->test()) {
    if (mode) cb->other(this);
    else cb->invoke(this, value);
   }
  }
  hooks->end(this, 0);
 }
}

// From src/ThirdParty_Scaleform/0x00967510_FUN_00967510.cpp
// FUNCTION: 0x00967510
bool MovieImpl::GotoLabeledFrame(const char* label, int offset) {
 int frame = -1;
 if (lookup->f30(label, &frame, 0)) {
  f108(frame + offset);
  return true;
 }
 FUN_00966E90((Holder*)((char*)this + 0x10), "Error: MovieImpl::GotoLabeledFrame('%s') unknown label\n", label);
 return false;
}

// From src/ThirdParty_Scaleform/0x00967F80_FUN_00967F80.cpp
// FUNCTION: 0x00967F80
bool ScaleformThing::FUN_00967F80() {
 if (unk1A8 < 0) { unsigned char b = flags8C >> 4; if (b & 1) { ScaleformThing* p = unk1B0 ? unk1B0 : unk70; if (p) return p->FUN_00966E00(); } }
 return false;
}
