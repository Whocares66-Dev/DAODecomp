#include <intrin.h>

struct Buffer {
    void FUN_00985DD0(int a, const wchar_t* source, int count);
    void FUN_0098B960(int, int, int, int);
    void FUN_0098BD20(int, int);
};
struct Obj {
    void FUN_00989F00();
};
struct State {};
void __fastcall FUN_00998C80(State* self);

struct Owner {
    int pad0[4];
    int unk10;
    int pad14;
    int unk18;
    Obj obj;
    int unk20;
    void FUN_00998DA0();
    void FUN_00998DD0(const wchar_t* source, int count);
};

struct FUN_00990BB0_This { void FUN_00990BB0(int); };
struct FUN_009DBEF0_t { void* Find(int); };
void* __fastcall FUN_009940B0(char*);
struct FUN_009995F0_This { char pad0[0x10]; char* unk10; char pad14[0x51]; unsigned char unk65; void FUN_009995F0(unsigned, int, int); };
struct Record { int a, b, c; char pad[12]; int x,y,z; char w; };
struct Item { int x,y,z; char w; char pad[3]; };
struct FUN_009997B0_This {
 char pad0[0x14]; FUN_009995F0_This* unk14; char pad18[0x20]; unsigned unk38; char pad3c[0xc]; unsigned char unk48; char pad49[3]; Item items[5]; char pad9c[4]; int keys[10]; unsigned char count;
 void FUN_009997B0(int a, unsigned b, int index);
};
// Adds a record and updates the affected range.

typedef struct {
    virtual void unk00();
    virtual void unk04();
    virtual unsigned unk08();
} Interface;

// Returns the enclosing object when the virtual type is in the supported range.

#pragma intrinsic(_ReadWriteBarrier)
struct Ref { int pad[3]; int count; void FUN_009802B0(); };
struct GASObject {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5();
    virtual bool f6(int, void*, Ref*);
    bool FUN_0099AE60(int, GASObject*, Ref*);
    void* FUN_00983980(Ref**, int, int);
};
// Converts the supplied value and forwards it to virtual slot 6.

struct RefCount { char pad[12]; int count; };
struct Fallback;
struct ScaleformTarget { RefCount* value; };
struct ScaleformCaller { char pad[16]; ScaleformTarget* FUN_00982D00(Fallback*); };
struct RefThingCtor { unsigned char tag; unsigned char pad1, pad2, pad3; RefCount* value; int pad8[2]; RefThingCtor* FUN_00982C00(RefCount*); void FUN_00983360(); __forceinline void Set(RefCount* p) { if (tag >= 5) FUN_00983360(); tag = 5; value = p; ++p->count; } };
struct Fallback { char pad[0x78]; struct Context* context; };
struct Context { char pad[0x134]; RefCount* unk134; int unk138; RefCount* unk13C; };
struct Object { virtual void f0(); virtual void f1(); virtual int f2(); };
struct Args { int unk0; RefThingCtor* result; Object* object; char pad[12]; Fallback* fallback; };
// Sets the result to a context value or a value obtained from the input object.

// Forwards to a member at +4 (the callee's this), passing the pointer at +8.

struct Callee {
    void FUN_00984280(void* arg);
};

struct Holder {
    char pad0[4];
    Callee* target;   // +4
    void* arg;        // +8
};

struct Node;
struct Link { char pad[16]; Node* node; };
struct Node {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10();
    virtual bool test(int, int, int);
    Link* next;
};
// Searches the linked nodes using their virtual predicate.

__forceinline unsigned Scan(int* p) {
    unsigned limit=p[1], n=0;
    int* q=p+2;
    do { if (*q != -2) break; ++n; q+=6; } while(n<=limit);
    return n;
}
struct FUN_0099B7F0 { int* items; int* Function(int* out); };
// Finds the first occupied 24-byte entry and returns its owner and index.

// From src/ThirdParty_Scaleform/0x00998DD0_FUN_00998DD0.cpp
// FUNCTION: 0x00998DD0
void Owner::FUN_00998DD0(const wchar_t* source, int count) {
    FUN_00998C80((State*)this);
    Obj* p = (Obj*)((char*)this + 0x1c);
    p->FUN_00989F00();
    ((Buffer*)p)->FUN_00985DD0(unk18, source, count);
    ((Buffer*)p)->FUN_0098B960(unk18, unk10, 0, unk20);
    ((Buffer*)p)->FUN_0098BD20(unk18, unk10);
    FUN_00998DA0();
}

// From src/ThirdParty_Scaleform/0x009997B0_FUN_009997B0.cpp
// FUNCTION: 0x009997B0
void FUN_009997B0_This::FUN_009997B0(int a, unsigned b, int index) {
 unk48 = 1;
 if (count < 10) {
  FUN_009DBEF0_t* table = (FUN_009DBEF0_t*)FUN_009940B0(unk14->unk10);
  Record* r = (Record*)table->Find(keys[count++]);
  r->a = unk38;
  r->c = a;
  r->b = b;
  Item* item = &items[index];
  r->x = item->x;
  r->y = item->y;
  r->z = item->z;
  r->w = item->w;
  ((FUN_00990BB0_This*)unk14->unk10)->FUN_00990BB0((int)r);
  if (b > 0) {
   unk14->FUN_009995F0(unk38 + a + b, 0, unk14->unk65 & 0xffffff01);
   unk14->FUN_009995F0(unk38 + a, 0, unk14->unk65 & 0xffffff01);
  }
 }
}

// From src/ThirdParty_Scaleform/0x0099AD90_FUN_0099AD90.cpp
// FUNCTION: 0x0099AD90
void* __fastcall FUN_0099AD90(Interface* p) {
    switch (p->unk08()) { case 6: case 7: case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 20: case 21: case 22: case 23: case 24: case 25: case 26: case 27: case 28: case 29: case 30: case 31: case 32: case 33: case 34:
        return (char*)p - 16; }
    return 0;
}

// From src/ThirdParty_Scaleform/0x0099AE60_FUN_0099AE60.cpp
// FUNCTION: 0x0099AE60
bool GASObject::FUN_0099AE60(int a, GASObject* context, Ref* value) {
    bool result = f6(a, context->FUN_00983980(&value, a, -1), value);
    Ref* p = value;
    --p->count;
    _ReadWriteBarrier();
    if (p->count == 0) p->FUN_009802B0();
    return result;
}

// From src/ThirdParty_Scaleform/0x0099B360_FUN_0099B360.cpp
// FUNCTION: 0x0099B360
void FUN_0099B360(Args* a) {
 if (a->object->f2() == 0x17) { Context* c = a->fallback->context; RefThingCtor* r = a->result; if (r->tag >= 5) r->FUN_00983360(); r->tag = 5; r->value = c->unk134; ++r->value->count; return; }
 switch (a->object->f2()) { case 2: case 3: case 4: case 5: {
  RefThingCtor temp;
  RefCount* p = a->object ? (RefCount*)((char*)a->object - 0x6c) : 0;
  ScaleformTarget* target = ((ScaleformCaller*)temp.FUN_00982C00(p))->FUN_00982D00(a->fallback);
  RefThingCtor* r = a->result; if (r->tag >= 5) r->FUN_00983360(); r->tag = 5; r->value = target->value; ++r->value->count;
  if (temp.tag >= 5) temp.FUN_00983360();
 break; } default: { Context* c = a->fallback->context; RefThingCtor* r = a->result; if (r->tag >= 5) r->FUN_00983360(); r->tag = 5; r->value = c->unk13C; ++r->value->count; } }
}

// From src/ThirdParty_Scaleform/0x0099B440_FUN_0099B440.cpp
// FUNCTION: 0x0099B440
void FUN_0099B440(Holder* h)
{
    h->target->FUN_00984280(h->arg);
}

// From src/ThirdParty_Scaleform/0x0099B600_FUN_0099B600.cpp
// FUNCTION: 0x0099B600
Link* __fastcall FUN_0099B600(Node* p, void*, int a, int b) {
    while (p) {
        if (p->test(a, b, 0)) return (Link*)((char*)p - 16);
        Link* next = p->next;
        p = next ? (Node*)((char*)next + 16) : 0;
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x0099B7F0_FUN_0099B7F0.cpp
// FUNCTION: 0x0099B7F0
int* FUN_0099B7F0::Function(int* out) {
    int* p = items;
    FUN_0099B7F0* owner;
    unsigned n;
    if (!p) { owner=0; n=0; }
    else {
        n=Scan(p);
        owner=this;
    }
    out[1]=n; out[0]=(int)owner; return out;
}
