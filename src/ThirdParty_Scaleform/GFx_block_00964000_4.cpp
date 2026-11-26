
struct Outer;
struct Node;
struct Data { char pad[0x14]; int value; };
struct Ref { Data* data; };
struct Node { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f24(Ref*); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual int f38(); virtual void f3c(); virtual void f16(); virtual void f17(); virtual void f18(); virtual void f19(); virtual void f20(); virtual void f21(); virtual void f22(); virtual void f23(); virtual void unused24(); virtual void f25(); virtual void f26(); virtual void f27(); virtual void f28(); virtual void f29(); virtual void f30(); virtual void f31(); virtual void f32(); virtual void f33(); virtual void f34(); virtual void f35(); virtual void f36(); virtual unsigned f94(); char pad4[0x20]; Node* next; char pad28[0x42]; unsigned char flags; };
struct OuterVTable { void* slots[16]; void* (__thiscall *f40)(Outer*); };
struct Collection { void FUN_009DB570(int, Node*); };
struct Outer { OuterVTable* v; char pad4[0xa0]; Collection collection; };
void __fastcall FUN_00964E90(Outer*);
void* __fastcall FUN_0097B210(void*);
struct Target { void FUN_00958480(void*); };
// Adds a node, updates its flags, and performs type-dependent processing.

class GFxSprite {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual bool OnEvent(unsigned int*);
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual bool OnButtonEvent(unsigned int*);
    char pad04[0x20];
    GFxSprite* unk24;
    char pad28[0x64];
    unsigned short unk8C;
    char pad8E[0x11a];
    int unk1A8;
};

struct Context;
struct Ops { void (__fastcall *attach)(Context*); void (__fastcall *detach)(Context*, int); };
struct Context {
 virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4C(); virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5C(); virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6C(); virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7C(); virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8C(); virtual void v90(); virtual void v94(); virtual bool v98();
 int unk4; Ops* unk8; char padC[0x5c]; unsigned short unk68; char pad6A[0x22]; unsigned short unk8C; char pad8E[0x12a]; Context* unk1B8;
 Context* FUN_00965460(); void FUN_00965490(void*); Context* FUN_009654D0(); void FUN_009665D0(Context*);
};
void __fastcall FUN_00964E90(Context*);
// Updates the linked context and its parent relationship.

namespace GMemory { void* __stdcall Alloc(unsigned int); }
float FUN_00920110(float);
struct GFxDrawingContext {
    int unk0, unk4;
    struct Ref { void* f; void (__fastcall *Release)(GFxDrawingContext*, int); } *unk8;
    int pad[33];
    GFxDrawingContext() throw();
    void FUN_009DB7B0(float, float);
    void* operator new(unsigned int n) throw() { void* p = GMemory::Alloc(n); if (p) { ((int*)p)[1] = 0x56471e89; ((unsigned*)p)[2] = 0x9fe1234a; } return p; }
};
struct ScaleformObject {
    char pad[0x1b4];
    GFxDrawingContext* unk1B4;
    void FUN_0097B310();
    void FUN_009669F0(float, float);
};
// Creates a drawing context if needed and forwards scaled coordinates to it.

struct Inner { int pad[0xa8c / 4]; int* items; unsigned count; };
struct Owner { char pad0[0x9c]; Inner* inner; char padA0[0x1bc - 0xa0]; int enabled; int FUN_00966C20(); };

typedef struct {
    virtual void vf00();
    virtual void vf04();
    virtual int vf08();
} Query;
typedef struct {
    bool FUN_00966E00();
} Object;
// Walks linked objects until a flag is set or the chain ends.

// From src/ThirdParty_Scaleform/0x00965070_FUN_00965070.cpp
// FUNCTION: 0x00965070
void __fastcall FUN_00965070(Outer* self, void*, int a, Node* node, Ref* ref) {
 if (ref->data->value) node->f24(ref);
 for (Node* p = node->next; p; p = p->next) {
  if (p->f38()) { node->flags |= 1; node->f3c(); break; }
 }
 self->collection.FUN_009DB570(a, node);
 if (ref->data->value) switch (node->f94()) { case 2: case 3: case 4: case 5: {
  void* p = FUN_0097B210(node);
  ((Target*)self->v->f40(self))->FUN_00958480(p); break; }
 }
 FUN_00964E90(self);
}

// From src/ThirdParty_Scaleform/0x009652D0_GFxSprite_OnButtonEvent.cpp
// FUNCTION: 0x009652D0
bool GFxSprite::OnButtonEvent(unsigned int* event)
{
    if (!((unsigned char)(unk8C >> 4) % 2u)) return false;
    if (unk1A8 >= 0) return false;
    if (!OnEvent(event)) {
        GFxSprite* parent = unk24;
        if (parent) return parent->OnButtonEvent(event);
    }
    return false;
}

// From src/ThirdParty_Scaleform/0x009665D0_FUN_009665D0.cpp
// FUNCTION: 0x009665D0
void Context::FUN_009665D0(Context* p) {
 Context* a = FUN_00965460();
 if (a) a->FUN_00965490(0);
 a = FUN_009654D0();
 if (a) a->FUN_009665D0(0);
 if (unk1B8 && !v98()) unk1B8->unk8->detach(unk1B8, 0);
 unk8C &= 0x7fff;
 unk1B8 = p;
 if (p) {
  p->unk8->attach(p);
  unk68 = 0;
  a = p->FUN_009654D0();
  if (a) a->FUN_009665D0(0);
  p->FUN_00965490(this);
 }
 FUN_00964E90(this);
}

// From src/ThirdParty_Scaleform/0x009669F0_FUN_009669F0.cpp
// FUNCTION: 0x009669F0
void ScaleformObject::FUN_009669F0(float x, float y) {
    if (!unk1B4) {
        GFxDrawingContext* p = new GFxDrawingContext;
        if (unk1B4) unk1B4->unk8->Release(unk1B4, 0);
        unk1B4 = p;
    }
    unk1B4->FUN_009DB7B0(FUN_00920110(x), FUN_00920110(y));
    FUN_0097B310();
}

// From src/ThirdParty_Scaleform/0x00966C20_FUN_00966C20.cpp
// FUNCTION: 0x00966C20
int Owner::FUN_00966C20() {
    unsigned count = inner->count;
    if (enabled) {
        unsigned i = 0;
        if (count > 0) {
            int* p = inner->items;
            do { if (*p == (int)this) return i; ++i; ++p; } while (i < count);
        }
    }
    return -1;
}

// From src/ThirdParty_Scaleform/0x00966E00_FUN_00966E00.cpp
// FUNCTION: 0x00966E00
bool Object::FUN_00966E00() {
    char* p = (char*)this;
    while (!p[0x39] && !p[0x38]) {
        char* child = *(char**)(p + 0x14);
        for (;;) {
            if (!child) return false;
            char* base = *(char**)(p + 0x14);
            if (((Query*)(base + 0x10))->vf08() == 11) break;
            child = *(char**)(child + 0x14);
        }
        p = child;
    }
    return true;
}
