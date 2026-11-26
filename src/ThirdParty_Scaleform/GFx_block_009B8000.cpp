#include <intrin.h>

class GASBooleanObject {
public:
    int pad0[8];
    unsigned char value;
    const char* vfunction2(int unused);
};

struct Node;
struct NodeVt { int pad0; void (__fastcall *release)(Node* self, int zero); };
struct Node { int unk0; int unk4; NodeVt* owner; };
struct Holder {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14();
    virtual void Apply(void* a, Node* b);
};
struct Src { void FUN_00939640(Node** out, int n); };
struct Arg { char pad[0x78]; Src* src; };
struct Target { int unk0; int unk4; int unk8; int unkC; Holder h10; void FUN_009B93E0(Arg* arg); };

// Applies the node produced by arg->src to this->h10, then releases it.

extern int DAT_009B92F0;

class GASCFunctionObject { public: virtual ~GASCFunctionObject(); int pad[3]; GASCFunctionObject(int*); };
class GASBooleanCtorFunction : public GASCFunctionObject { public: GASBooleanCtorFunction(int); virtual ~GASBooleanCtorFunction(); static int vftable_at_10; int* unk10; };

struct Record {
    unsigned char type;
    unsigned char pad[3];
    unsigned value;
    void FUN_00983360();
};

template<class T, class E> class GASPrototype { public: GASPrototype(int*, int, int); int pad[3]; };
class GASEnvironment;
extern int DAT_00B51E20;
class GASSoundProto : public GASPrototype<class GASSoundObject, GASEnvironment> {
public:
    static int vftable;
    static int vftable_at_10;
    GASSoundProto(int*, int, int);
    void FUN_009AC430(int*, int*, int);
};

struct Object {
    virtual void v0();
    virtual void v1();
    virtual int v2();
    virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual bool v18();
};
struct State { char flag; void FUN_00983360(); void FUN_00984200(void*); };
struct Args { int unk0; State* unk4; Object* unk8; int unkC[3]; int unk18; };
void FUN_009A42A0(int, Object*, Object*);
// Updates the state based on the attached object's type and status.

// From src/ThirdParty_Scaleform/0x009B9170_FUN_009B9170.cpp
// FUNCTION: 0x009B9170
const char* GASBooleanObject::vfunction2(int unused)
{
    return value ? "true" : "false";
}

// From src/ThirdParty_Scaleform/0x009B93E0_FUN_009B93E0.cpp
// FUNCTION: 0x009B93E0
void Target::FUN_009B93E0(Arg* arg)
{
    Node* n;
    arg->src->FUN_00939640(&n, 5);
    h10.Apply(&arg->src, n);
    if (n)
        n->owner->release(n, 0);
}

// From src/ThirdParty_Scaleform/0x009B9430_FUN_009B9430.cpp
// FUNCTION: 0x009B9430
GASBooleanCtorFunction::GASBooleanCtorFunction(int) : GASCFunctionObject(&DAT_009B92F0) { unk10 = &GASBooleanCtorFunction::vftable_at_10; }

// From src/ThirdParty_Scaleform/0x009B99D0_FUN_009B99D0.cpp
// FUNCTION: 0x009B99D0
void FUN_009B99D0(Record** holder)
{
    Record* record = holder[1];
    if (record->type >= 5)
        record->FUN_00983360();
    record->value = 0;
    _ReadWriteBarrier();
    record->type = 4;
}

// From src/ThirdParty_Scaleform/0x009B9CA0_GASSoundProto_GASSoundProto.cpp
// FUNCTION: 0x009B9CA0
GASSoundProto::GASSoundProto(int* a, int b, int c)
    : GASPrototype<GASSoundObject, GASEnvironment>(a, b, c) {
    *(int*)this = (int)&GASSoundProto::vftable;
    *(int*)((char*)this + 0x10) = (int)&GASSoundProto::vftable_at_10;
    FUN_009AC430(a, &DAT_00B51E20, b);
}

// From src/ThirdParty_Scaleform/0x009BAD10_FUN_009BAD10.cpp
// FUNCTION: 0x009BAD10
void FUN_009BAD10(Args* a) {
    if (a->unk8 && a->unk8->v2() == 0x19 && !a->unk8->v18()) {
        Object* p = a->unk8;
        char* base = p ? (char*)p - 0x10 : 0;
        Object* q = base ? (Object*)(base + 0x10) : 0;
        Object* r = base ? (Object*)(base + 0x10) : 0;
        FUN_009A42A0(a->unk18, r, q);
        a->unk4->FUN_00984200(base);
    } else {
        State* s = a->unk4;
        s->FUN_00983360();
        s->flag = 1;
    }
}
