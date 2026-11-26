#include <math.h>

typedef void (__thiscall *Method)(void*);
typedef void* (__thiscall *Getter)(void*);

namespace GMemory { void __stdcall Free(void*); }
struct FUN_009D0C90 { void Dispose(); char data[0x14]; };
struct FUN_009D78F0 { void Dispose(); };
struct Ref { void* pad[2]; void (__fastcall **vtable)(Ref*, int); };
struct Object {
 char pad0[0x18]; Ref* a; Ref* b; Ref* c; char pad24[0x14];
 FUN_009D0C90 d38, d4c, d60, d74, d88; char pad9c[0x10]; void* ac;
 FUN_009D0C90 b0; char padc4[8]; void* cc; char padd0[8]; void* d8;
 char paddc[0x38]; FUN_009D0C90 d114, d128; char pad13c[0x20]; FUN_009D78F0 d15c;
};
// Releases the object's embedded containers, allocations, and references.

struct Entry { int unk0, unk4, unk8, unkC; float x, y, right, bottom, dx, dy; };
struct Input { Entry* entries; };
struct Item { unsigned x,y,index; };
struct Row { unsigned first,count; };
struct S {
 char pad0[0x14]; unsigned unk14; char pad18[0x10]; unsigned unk28; char pad2c[8]; Item** unk34; unsigned unk38; unsigned unk3c; char pad40[8]; Row** unk48; char pad4c[4]; unsigned unk50; char pad54[0x10]; unsigned unk64;
 void FUN_0097A0B0(unsigned,unsigned,unsigned);
 void FUN_009E30C0();
};
struct FUN_0097A2C0_Class { char pad0[0x24]; S data; int FUN_0097A2C0(Input*, unsigned, unsigned, int); };
// Packs rectangles and updates their positions.

struct Buffer356 {
    int data[89];
    void FUN_0097A130(int, int, int, int, int, int);
    void FUN_0097AB80(int*);
    void FUN_0097A200();
};

struct ScaleformObject {
    int pad0[35];
    unsigned short flags;
    void SetFlag(char enabled);
};

// Sets or clears the corresponding Scaleform object flag bits.

__forceinline int IsType(unsigned n) {
    switch (n) {
    case 2: case 3: case 4: case 5: return 1;
    default: return 0;
    }
}
// Returns the object when its virtual type code is between 2 and 5.

struct EventData {
    int id;
    int a;
    short b;
    char c;
    char d;
    char e;
    char f;
};

struct Holder {
    void FUN_00956140(void* who);
};

struct GFxCharacterX {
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
    virtual Holder* GetHolder();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual bool OnEvent(const EventData& ev);

    char pad[0x66];
    unsigned char flags6a;

    void Fn();
};

struct FUN_0097B2E0_Class {
    int pad0[24]; float unk60; float unk64; unsigned short unk68; unsigned char unk6A;
    void FUN_0097B2E0(float a, float b, bool flag);
};

// Stand-in for the class of param_1 (callee's owner; ecx = param_1 at the call).
class ScaleformTarget {
public:
    void FUN_0094D400(void* p);
};

// Stand-in owner: a flag at +4 and a sub-object at +0xc.
class ScaleformOwner {
public:
    int unk0;
    volatile int flag4;
    int unk8;
    int unk0C;

    // Calls param->FUN_0094D400(&unk0C) when flag4 is zero.
    void Method(ScaleformTarget* param_1);
};

class GFxASCharacter {
public:
    char pad0[0x40];
    float x;
    float y;
    char pad1[0x8c - 0x48];
    unsigned short flags;
    void vfunction2();
};

// From src/ThirdParty_Scaleform/0x0097A200_FUN_0097A200.cpp
// FUNCTION: 0x0097A200
void __fastcall FUN_0097A200(Object* p) {
 p->d15c.Dispose(); p->d128.Dispose(); p->d114.Dispose();
 if (p->d8) GMemory::Free(p->d8);
 if (p->cc) GMemory::Free(p->cc);
 p->b0.Dispose();
 if (p->ac) GMemory::Free(p->ac);
 p->d88.Dispose(); p->d74.Dispose(); p->d60.Dispose(); p->d4c.Dispose(); p->d38.Dispose();
 Ref* c = p->c; if (c) c->vtable[1](c,0);
 Ref* b = p->b; if (b) b->vtable[1](b,0);
 Ref* a = p->a; if (a) a->vtable[1](a,0);
}

// From src/ThirdParty_Scaleform/0x0097A2C0_FUN_0097A2C0.cpp
// FUNCTION: 0x0097A2C0
int FUN_0097A2C0_Class::FUN_0097A2C0(Input* input, unsigned start, unsigned end, int base) {
 S* p = &data; p->unk14=0; p->unk28=0; p->unk3c=0; p->unk50=0; p->unk64=0;
 for(unsigned i=start;i<end;++i) {
  Entry& e=input->entries[i];
  if(e.unk8 == -1) {
   float r=(float)ceil(e.right); float x=e.x; float b=(float)ceil(e.bottom);
   p->FUN_0097A0B0((unsigned)(r-(float)floor(x)),(unsigned)(b-(float)floor(e.y)),i);
  }
 }
 data.FUN_009E30C0();
 for(unsigned i=0;i<data.unk3c;++i) {
  Row& row=data.unk48[i>>4][i&15];
  for(unsigned j=0;j<row.count;++j) {
   unsigned n=row.first+j; Item& item=data.unk34[n>>8][n&255]; Entry& e=input->entries[item.index];
   float r=(float)ceil(e.right), x=e.x, b=(float)ceil(e.bottom), y=e.y;
   e.dx=(float)item.x-e.x; e.dy=(float)item.y-e.y; e.x=(float)item.x; e.y=(float)item.y;
   e.right=(float)(item.x+(unsigned)(r-(float)floor(x)));
   e.bottom=(float)(item.y+(unsigned)(b-(float)floor(y)));
   e.unkC=i+base;
  }
 }
 return data.unk3c+base;
}

// From src/ThirdParty_Scaleform/0x0097ACF0_FUN_0097ACF0.cpp
// FUNCTION: 0x0097ACF0
void FUN_0097ACF0(int a, int* b, int c, int d, int e, int f, int g)
{
    Buffer356 local;
    if (a && c) {
        local.FUN_0097A130(a, c, d, e, f, g);
        local.FUN_0097AB80(b);
        local.FUN_0097A200();
    }
}

// From src/ThirdParty_Scaleform/0x0097AFF0_FUN_0097AFF0.cpp
// FUNCTION: 0x0097AFF0
void ScaleformObject::SetFlag(char enabled)
{
    if (enabled != 0) {
        flags |= 0x600;
        return;
    }
    flags = (flags & 0xfdff) | 0x400;
}

// From src/ThirdParty_Scaleform/0x0097B170_FUN_0097B170.cpp
// FUNCTION: 0x0097B170
void __fastcall FUN_0097B170(void* object)
{
    void* result = ((Getter*)*(void**)object)[18](object);
    ((Method*)*(void**)result)[3](result);
}

// From src/ThirdParty_Scaleform/0x0097B210_FUN_0097B210.cpp
// FUNCTION: 0x0097B210
void* __fastcall FUN_0097B210(void* p) {
    int (__thiscall ***v)(void*) = (int (__thiscall ***)(void*))p;
    unsigned char b = (unsigned char)IsType((*v)[37](p));
    return b ? p : 0;
}

// From src/ThirdParty_Scaleform/0x0097B240_FUN_0097B240.cpp
// FUNCTION: 0x0097B240
void GFxCharacterX::Fn()
{
    if (flags6a & 2) {
        GetHolder()->FUN_00956140(this);
    }
    EventData ev;
    ev.a = 0;
    ev.b = 0;
    ev.c = 0;
    ev.e = 0;
    ev.f = 0;
    ev.id = 4;
    ev.d = (char)0xff;
    OnEvent(ev);
}

// From src/ThirdParty_Scaleform/0x0097B2E0_FUN_0097B2E0.cpp
// FUNCTION: 0x0097B2E0
void FUN_0097B2E0_Class::FUN_0097B2E0(float a, float b, bool flag) {
    unk60 = a;
    unk6A = (flag ? 8 : 4) | (unk6A & 0xF3);
    unk64 = b;
}

// From src/ThirdParty_Scaleform/0x0097B360_FUN_0097B360.cpp
// FUNCTION: 0x0097B360
void ScaleformOwner::Method(ScaleformTarget* param_1)
{
    if (flag4 == 0) {
        param_1->FUN_0094D400(&unk0C);
    }
}

// From src/ThirdParty_Scaleform/0x0097B380_FUN_0097B380.cpp
// FUNCTION: 0x0097B380
void GFxASCharacter::vfunction2() {
    if (fabsf(x) < 0.0010000000474974513f && fabsf(y) < 1.0f)
        flags |= 2;
    else
        flags &= 0xfffd;
}
