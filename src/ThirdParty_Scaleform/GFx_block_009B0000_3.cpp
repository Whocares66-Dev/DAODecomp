
struct Data;
struct Vt { int f0; void (__fastcall *f1)(void* self, int edx); };
struct Inner { int unk0; int unk4; Vt* vt; };
struct Item { void FUN_00974D90(int a); };
void __fastcall FUN_009CEB60(Data *p);

template<class T> struct GArrayDataBase {
    int unk0;
    int count;
    int unk8;
    int unkC;
    void Clear();
};

struct Obj : GArrayDataBase<int> {
    Item* unk10;
    char pad14[0x74 - 0x14];
    volatile unsigned char flag0 : 1;
    char pad75[0x98 - 0x75];
    Data* data98;
    char pad9c[0xc4 - 0x9c];
    Inner* unkC4;
    void FUN_009B27E0(int a, int b);
    void FUN_009B2970();
};

// Destroys contents: releases the item, clears the array.

#pragma pack(push,4)
struct Value { unsigned char type; union { double number; int data[3]; }; __declspec(nothrow) Value() : type(0) {} __declspec(nothrow) Value(const Value& src) { FUN_00982A50(&src); } __declspec(nothrow) ~Value() throw() { if(type>=5) FUN_00983360(); } __declspec(nothrow) void FUN_00982A50(const Value*); __declspec(nothrow) void FUN_00983360() throw(); __declspec(nothrow) void FUN_00983480(const Value*); __declspec(nothrow) double FUN_00983A20(void*); };
#pragma pack(pop)
struct Interface { virtual void f0(); virtual void f1(); virtual int f2(); virtual void f3(); virtual void f4(); virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11(); virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15(); virtual void f16(); virtual void f17(); virtual bool f18(); };
struct Object { virtual void f0(); __declspec(nothrow) virtual void f1(void*,Value*); };
struct State { int unk0; Value* result; Interface* iface; int pad[3]; void* args; int count; __declspec(nothrow) char* FUN_00983430(unsigned); };
// Converts an argument to a number or delegates to an object's method.

struct Ref {
    int pad[2];
    struct VTable { void* first; void (__fastcall *release)(Ref*, int); } *vt;
};
struct SourceValue { void FUN_00939640(Ref**, int); };
struct Source { int pad[30]; SourceValue* value; };
struct Target {
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c();
    virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c();
    virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c();
    virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3c(SourceValue**, Ref*);
};
struct FUN_009B2FA0_Class {
    int pad[4]; Target target;
    void FUN_009B2FA0(Source* source);
};
// Passes a source value and its retrieved reference to the target.

class GASObject {
public:
    void FUN_009B2FF0(void* value, int count);
};

class GASNumberObject {
public:
    void vfunction2(int unused);
};

struct Entry { int unk0; short unk4; short unk6; int unk8; char unkC, unkD; short unkE; };
struct Unk009B3B70 {
    Entry entries[100];
    unsigned index;
    unsigned unk644;
    unsigned count;
    void FUN_009B3B70(short, char, int, int, char);
};
// Adds an entry to the bounded circular queue.

void __fastcall FUN_009B3B40(void* object);

#pragma pack(push, 1)
class ScaleformObject
{
public:
    int pad0[4];
    int pad10[0x193];
    int unk65c[7];
    unsigned char unk678;
    unsigned short unk679;
    unsigned char unk67b;

    void FUN_009B3C00();
};
#pragma pack(pop)

// From src/ThirdParty_Scaleform/0x009B2970_FUN_009B2970.cpp
// FUNCTION: 0x009B2970
void Obj::FUN_009B2970()
{
    if (unk10)
        unk10->FUN_00974D90(unkC);
    flag0 = 1;
    FUN_009B27E0(0, count);
    if (unkC4)
        unkC4->vt->f1(unkC4, 0);
    FUN_009CEB60((Data*)((char*)this + 0x98));
    Clear();
}

// From src/ThirdParty_Scaleform/0x009B2D20_FUN_009B2D20.cpp
// FUNCTION: 0x009B2D20
__declspec(nothrow) void FUN_009B2D20(State* s) {
 if (s->iface && s->iface->f2()==9 && !s->iface->f18()) {
  Object* obj = s->iface ? (Object*)((char*)s->iface-16) : 0;
  Value v(s->count > 0 ? *(Value*)s->FUN_00983430(0) : Value());
  obj->f1(s->args,&v);
  s->result->FUN_00983480(&v);
 } else {
  double n = s->count == 0 ? 0.0 : ((Value*)s->FUN_00983430(0))->FUN_00983A20(s->args);
  Value* result=s->result;
  if(result->type>=5) result->FUN_00983360();
  result->type=3; result->number=n;
 }
}

// From src/ThirdParty_Scaleform/0x009B2FA0_FUN_009B2FA0.cpp
// FUNCTION: 0x009B2FA0
void FUN_009B2FA0_Class::FUN_009B2FA0(Source* source) {
    Ref* ref;
    source->value->FUN_00939640(&ref, 4);
    target.f3c(&source->value, ref);
    if (ref) ref->vt->release(ref, 0);
}

// From src/ThirdParty_Scaleform/0x009B3200_FUN_009B3200.cpp
// FUNCTION: 0x009B3200
void GASNumberObject::vfunction2(int unused)
{
    void* value = (char*)this + 0x28;
    ((GASObject*)((char*)this - 0x10))->FUN_009B2FF0(value, 10);
}

// From src/ThirdParty_Scaleform/0x009B3B70_FUN_009B3B70.cpp
// FUNCTION: 0x009B3B70
void Unk009B3B70::FUN_009B3B70(short a, char b, int c, int d, char e) {
    if (count < 100) {
        entries[index].unk4 = a;
        entries[index].unkC = b;
        entries[index].unk0 = c;
        entries[index].unk8 = d;
        entries[index].unkD = e;
        ++index;
        if (index >= 100) index = 0;
        ++count;
    }
}

// From src/ThirdParty_Scaleform/0x009B3C00_FUN_009B3C00.cpp
// FUNCTION: 0x009B3C00
void ScaleformObject::FUN_009B3C00()
{
    FUN_009B3B40((char*)this + 0x10);
    unk65c[0] = 0;
    unk65c[1] = 0;
    unk65c[2] = 0;
    unk65c[3] = 0;
    unk65c[4] = 0;
    unk65c[5] = 0;
    unk65c[6] = 0;
    unk678 = 0;
    unk679 = 0;
    unk67b = 0;
}
