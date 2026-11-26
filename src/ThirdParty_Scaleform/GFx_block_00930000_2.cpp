
typedef void (__thiscall *Callback0)(void*);
typedef void (__fastcall *Callback1)(void*, int);

struct Entry { void FUN_00983A20(int*); void FUN_00983360(); };
struct State { int unk0; char* unk4; int unk8[4]; int* unk18; char* FUN_00983430(unsigned); };
double __cdecl _CIasin();

struct GFxRes {
    char pad[0xE4];
    bool flag;
};

struct GFxProvider {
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
    virtual GFxRes* GetRes();
};

struct GFxHolder {
    char pad[0x74];
    GFxProvider* provider;
    bool GetFlag();
};

struct MemberVisitor {
    virtual ~MemberVisitor();
    int unk4;
    int unk8;
    unsigned char unkC;
    unsigned char unkD;
    MemberVisitor(int a, int b, unsigned char c, unsigned char d);
};

struct VTable1 { void* pad[16]; void* (__thiscall *method)(void*); };
struct Object1 { VTable1* vtable; };
struct VTable2 { void* pad[3]; void* (__thiscall *method)(void*, int); };
struct Object2 { VTable2* vtable; };
struct VTable3 { void* pad; void (__fastcall *method)(void*, int); };
struct Object3 { char pad[8]; VTable3* vtable; };
struct Data1 { char pad[0x74]; Object1* object; };
struct Data2 { char pad[0x18]; Data1* data; };
void __fastcall FUN_009AF210(Object3*);
// Obtains an object and invokes its initialization and virtual operation.

struct FUN_00933370_Argument;
struct FUN_00933370_Callbacks {
    void (__fastcall *unk0)(FUN_00933370_Argument*);
    void (__fastcall *unk4)(FUN_00933370_Argument*, int);
};
struct FUN_00933370_Argument { int unk0, unk4; FUN_00933370_Callbacks* unk8; };
struct FUN_00933370_State {
    FUN_00933370_Argument* unk0;
    bool unk4;
    int unk8;
};
// Initializes the state and retains the supplied pointer.

// Stand-in: a holder of a pointer at +0 and a flag at +4; returns the pointer
// offset by 0x6c or 0x10 depending on the flag, or null when the pointer is null.
struct Holder09333B0 {
    char* ptr;          // +0x00
    unsigned char flag; // +0x04
    char* GetOffset();
};

struct FUN_00933850_Object {
    char pad0[0xd8];
    int* items;
    int count;
    int FUN_00933850(int index);
};

class Stub {
public:
    virtual void unused();
    virtual void invoke(int, int, int*);
    Stub* GetDword_0x4();
};

// Invokes the wrapped object's second virtual method when present.

typedef void (__thiscall *Callback)(void*, int, int, void*);
typedef struct { Callback* vtable; } Object;
typedef struct { int unk0; Object* unk4; char unk8; } Args;
// Invokes the object's callback when the flag and object are present.

// From src/ThirdParty_Scaleform/0x00930060_FUN_00930060.cpp
// FUNCTION: 0x00930060
void FUN_00930060(State* self) {
    ((Entry*)self->FUN_00983430(0))->FUN_00983A20(self->unk18);
    double result = _CIasin();
    unsigned char* state = (unsigned char*)self->unk4;
    if (*state >= 5)
        ((Entry*)state)->FUN_00983360();
    *state = 3;
    *(double*)(state + 4) = result;
}

// From src/ThirdParty_Scaleform/0x00930CD0_FUN_00930CD0.cpp
// FUNCTION: 0x00930CD0
bool GFxHolder::GetFlag()
{
    return provider->GetRes()->flag;
}

// From src/ThirdParty_Scaleform/0x00931880_FUN_00931880.cpp
// FUNCTION: 0x00931880
void __fastcall FUN_00931880(char* object)
{
    void* target = *(void**)(object + 0x98);
    typedef void (__thiscall *Method)(void*);
    (*(Method**)target)[9](target);
}

// From src/ThirdParty_Scaleform/0x00931FF0_FUN_00931FF0.cpp
// FUNCTION: 0x00931FF0
MemberVisitor::MemberVisitor(int a, int b, unsigned char c, unsigned char d)
    : unk4(b), unk8(a), unkC(c), unkD(d) {}

// From src/ThirdParty_Scaleform/0x00933150_FUN_00933150.cpp
// FUNCTION: 0x00933150
void FUN_00933150(Data2* data) {
    char* p = (char*)data->data->object->vtable->method(data->data->object);
    Object2* q = (Object2*)(p + 0x10);
    Object3* result = (Object3*)q->vtable->method(q, 0x1a);
    if (result) {
        FUN_009AF210(result);
        result->vtable->method(result, 0);
    }
}

// From src/ThirdParty_Scaleform/0x00933330_FUN_00933330.cpp
// FUNCTION: 0x00933330
void* __fastcall FUN_00933330(void** self, void*, void* p, int value)
{
    self[0] = 0;
    if (p) {
        ((Callback0**)p)[2][0](p);
        if (self[0])
            ((Callback1**)self[0])[2][1](self[0], 0);
    }
    self[0] = p;
    *(char*)&self[1] = 1;
    self[2] = (void*)value;
    return self;
}

// From src/ThirdParty_Scaleform/0x00933370_FUN_00933370.cpp
// FUNCTION: 0x00933370
FUN_00933370_State* __fastcall FUN_00933370(FUN_00933370_State* self, int, FUN_00933370_Argument* p, int value) {
    self->unk0 = 0;
    if (p) {
        p->unk8->unk0(p);
        if (self->unk0) self->unk0->unk8->unk4(self->unk0, 0);
    }
    self->unk0 = p;
    self->unk4 = false;
    self->unk8 = value;
    return self;
}

// From src/ThirdParty_Scaleform/0x009333B0_FUN_009333B0.cpp
// FUNCTION: 0x009333B0
char* Holder09333B0::GetOffset() {
    if (flag != 0) {
        if (ptr != 0) {
            return ptr + 0x10;
        }
    } else if (ptr != 0) {
        return ptr + 0x6c;
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x00933850_FUN_00933850.cpp
// FUNCTION: 0x00933850
int FUN_00933850_Object::FUN_00933850(int index) {
    int difference = count - index;
    if (difference != 0)
        return items[difference - 1];
    return 0;
}

// From src/ThirdParty_Scaleform/0x00933BE0_FUN_00933BE0.cpp
// FUNCTION: 0x00933BE0
void FUN_0090CDB0(Stub* object, int value, int extra)
{
    Stub* target = object->GetDword_0x4();
    if (target)
        target->invoke(34, value, &extra);
}

// From src/ThirdParty_Scaleform/0x00933C10_FUN_00933C10.cpp
// FUNCTION: 0x00933C10
void FUN_00933C10(Args* arg, int value, ...) {
    if (arg->unk8 && arg->unk4)
        arg->unk4->vtable[1](arg->unk4, 0x40, value, &value + 1);
}
