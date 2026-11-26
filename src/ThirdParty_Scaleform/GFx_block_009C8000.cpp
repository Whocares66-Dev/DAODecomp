
typedef struct { void FUN_00920370(void*, const char*, void*); } PropertyRegistrar;
// Registers color transform multiplier and offset properties.

template<class T, class E> class GASPrototype { public: GASPrototype(int*, int, int); int pad[3]; };
class GASIme;
class GASEnvironment;
extern int DAT_00B54960;

class GASImeProto : public GASPrototype<GASIme, GASEnvironment> {
public:
    static int vftable;
    static int vftable_at_10;
    GASImeProto(int*, int, int);
    void FUN_009AC430(int*, int*, int);
};

class GFxHolder {
public:
    virtual void unk0();
    virtual void Invoke(int, int, int*);
};
class FUN_00982E00_type {
public:
    virtual void unk0();
    virtual bool unk4();
    GFxHolder* Forward();
};
// Invokes the returned object's slot 1 when the input passes its slot 1 check.

struct ScaleformParam {
    int pad0[59];
    float unkEC;
};
struct ScaleformThing {
    int pad0[11];
    int unk2C;
    float unk30;
    void Update(ScaleformParam* param);
};
// Updates the float at +0x30 using the integer at +0x2c, scaled by 0.001, and the parameter float at +0xec.

struct RefCounted { int pad[3]; int refs; };
struct Source { int** vtable; };
struct FUN_009CBE80_Class {
    int pad0[3];
    int a, b, c, d;
    RefCounted* ref;
    int e, f, g;
    int pad2c;
    volatile float value;
    int h, i;
    unsigned char flag0, flag1;
    int pad1[2];
    void FUN_00980E00(void*, int);
    FUN_009CBE80_Class(void* p, Source* s);
};

// Initializes fields and retains the reference supplied by the source.

// From src/ThirdParty_Scaleform/0x009C8350_FUN_009C8350.cpp
// FUNCTION: 0x009C8350
void FUN_009C8350(char* a, char* b, char* c)
{
    a += 0x78;
    PropertyRegistrar* registrar = (PropertyRegistrar*)(b + 0x10);
    registrar->FUN_00920370(a, "redMultiplier", c);
    registrar->FUN_00920370(a, "greenMultiplier", c + 0x10);
    registrar->FUN_00920370(a, "blueMultiplier", c + 0x20);
    registrar->FUN_00920370(a, "alphaMultiplier", c + 0x30);
    registrar->FUN_00920370(a, "redOffset", c + 0x40);
    registrar->FUN_00920370(a, "greenOffset", c + 0x50);
    registrar->FUN_00920370(a, "blueOffset", c + 0x60);
    registrar->FUN_00920370(a, "alphaOffset", c + 0x70);
}

// From src/ThirdParty_Scaleform/0x009CB120_GASImeProto_GASImeProto.cpp
// FUNCTION: 0x009CB120
GASImeProto::GASImeProto(int* a, int b, int c)
    : GASPrototype<GASIme, GASEnvironment>(a, b, c) {
    *(int*)this = (int)&GASImeProto::vftable;
    *(int*)((char*)this + 0x10) = (int)&GASImeProto::vftable_at_10;
    FUN_009AC430(a, &DAT_00B54960, b);
}

// From src/ThirdParty_Scaleform/0x009CB460_FUN_009CB460.cpp
// FUNCTION: 0x009CB460
void FUN_009CB460(FUN_00982E00_type* object, int arg, int value)
{
    if (object->unk4()) {
        GFxHolder* result = object->Forward();
        if (result)
            result->Invoke(0x21, arg, &value);
    }
}

// From src/ThirdParty_Scaleform/0x009CBD50_FUN_009CBD50.cpp
// FUNCTION: 0x009CBD50
void ScaleformThing::Update(ScaleformParam* param) {
    unk30 = (float)unk2C * 0.0010000000474974513 + param->unkEC;
}

// From src/ThirdParty_Scaleform/0x009CBD70_FUN_009CBD70.cpp
// FUNCTION: 0x009CBD70
float __fastcall FUN_009CBD70(int* self, void*, float time, float duration)
{
    int interval;
    if (self[11] < duration * 1000.0 / 10.0)
        interval = (int)(duration * 1000.0 / 10.0);
    else
        interval = self[11];
    if (!interval) return 0.0f;
    int value = (int)((time - *(float*)(self + 12)) * 1000.0 + interval);
    return (float)((value / interval) * interval) * 0.0010000000474974513;
}

// From src/ThirdParty_Scaleform/0x009CBE80_FUN_009CBE80.cpp
// FUNCTION: 0x009CBE80
FUN_009CBE80_Class::FUN_009CBE80_Class(void* p, Source* s) {
    FUN_00980E00(p, 0);
    a = 0; b = 0; c = 0; d = 0;
    ref = reinterpret_cast<RefCounted*>(s->vtable[4]);
    ++ref->refs;
    e = 0; f = 0; g = 0;
    value = 0.0f;
    pad2c = 0;
    h = 0; i = 0;
    flag1 = 0;
    flag0 = 1;
}
