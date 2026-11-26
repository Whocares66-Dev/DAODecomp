
class GFxConstShapeNoStyles { public: void vfunction5(int a, float b, int c, int d); void FUN_0094A480(int, float, int, int, float); };
extern float DAT_00AE752C;

struct Wrapper {
    void FUN_00949740(int, int, int, int, int, int, int);
    void FUN_0094C350(int a, int b, int c, int d, int e);
};

// Forwards parameters to FUN_00949740 with two null output arguments.

class GFxConstShapeWithStyles {
public:
    int pad0[0x48 / 4];
    float field_0x48;
    void FUN_0094A480(int, float, int, int, float);
    void vfunction5(int param1, float param2, int param3, int param4);
};

class GFxShapeWithStyles {
public:
    int pad0[0x74 / 4];
    float field_0x74;
    void FUN_0094A640(int, float, int, int, float);
    void vfunction5(int param1, float param2, int param3, int param4);
};

struct GFxResourceData {
    void FUN_0094A7D0(int value, float amount);
};
struct GFxShapeCharacterDef {
    int pad0[4];
    GFxResourceData resource;
    void vfunction13(int value, float amount);
};

// Returns the 16-byte value at +0x4c by copy.
struct Value {
    float x;
    float y;
    float z;
    float w;
    Value() {}
    Value(const Value& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
};

struct Object {
    int pad[0x4c / 4];
    Value unk4C;
    Value FUN_0094CB70();
};

class GMemory { public: static void __stdcall Free(void*); };
template<class T> class GArrayDataBase { public: T* data; unsigned size; unsigned capacity; void Clear(); };
// Destroys the entries and frees their array and its storage.

struct Unknown94D2A0 {
    int pad[35];
    unsigned short unk8C;
    void FUN_0094D2A0(bool value);
};

struct Inner { void FUN_00982A50(void* p); };
struct Thing {
    int* ref;
    Inner inner;
    int unk8[3];
    int unk14;
    unsigned char unk18;
    Thing* FUN_0094D3A0(int* p, void* value, unsigned char flag);
};

struct ScaleformResult { int FUN_00934930(void*, int); };
struct ScaleformTarget {
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c();
    virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c();
    virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c();
    virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3c();
    virtual void f40(); virtual void f44(); virtual void f48(); virtual void f4c();
    virtual void f50(); virtual void f54(); virtual void f58(); virtual ScaleformResult* f5c();
};
struct ScaleformOwner { int pad[9]; ScaleformTarget* unk24; int FUN_0094D400(void*); };
// Returns the result of forwarding the argument through the object at +0x24.

struct LinkHolder {
    int pad0[0xb14 / 4];
    int* unkB14;
    void FUN_0094D510(int* link);
};

// Appends the supplied link to the chain at +0xb14.

// From src/ThirdParty_Scaleform/0x0094C300_FUN_0094C300.cpp
// FUNCTION: 0x0094C300
void GFxConstShapeNoStyles::vfunction5(int a, float b, int c, int d) {
    FUN_0094A480(a, b, c, d, DAT_00AE752C);
}

// From src/ThirdParty_Scaleform/0x0094C350_FUN_0094C350.cpp
// FUNCTION: 0x0094C350
void Wrapper::FUN_0094C350(int a, int b, int c, int d, int e) {
    FUN_00949740(a, b, c, d, 0, 0, e);
}

// From src/ThirdParty_Scaleform/0x0094C440_FUN_0094C440.cpp
// FUNCTION: 0x0094C440
void GFxConstShapeWithStyles::vfunction5(int param1, float param2, int param3, int param4) {
    FUN_0094A480(param1, param2, param3, param4, field_0x48);
}

// From src/ThirdParty_Scaleform/0x0094C470_FUN_0094C470.cpp
// FUNCTION: 0x0094C470
void GFxShapeWithStyles::vfunction5(int param1, float param2, int param3, int param4) {
    FUN_0094A640(param1, param2, param3, param4, field_0x74);
}

// From src/ThirdParty_Scaleform/0x0094C4A0_FUN_0094C4A0.cpp
// FUNCTION: 0x0094C4A0
void GFxShapeCharacterDef::vfunction13(int value, float amount) {
    resource.FUN_0094A7D0(value, amount);
}

// From src/ThirdParty_Scaleform/0x0094CB70_FUN_0094CB70.cpp
// FUNCTION: 0x0094CB70
Value Object::FUN_0094CB70()
{
    return unk4C;
}

// From src/ThirdParty_Scaleform/0x0094D0E0_FUN_0094D0E0.cpp
// FUNCTION: 0x0094D0E0
void FUN_0094D0E0(GArrayDataBase<void*>** array) {
    if (*array) {
        unsigned count = (*array)->size;
        for (unsigned i = 0; i < count; ++i) {
            void* entry = (*array)->data[i];
            if (entry) {
                typedef void (__thiscall *Destroy)(void*, unsigned);
                (*(Destroy**)entry)[0](entry, 1);
            }
        }
        GArrayDataBase<void*>* p = *array;
        unsigned cap = p->capacity; unsigned flags = cap >> 30;
        p->size = 0;
        if (!(flags ? (((unsigned char)(flags >> 1) & 1) && ((cap & 0x3fffffff) > 0) || (flags & 1)) : false)) {
            p->capacity = cap & 0xc0000000;
            if (p->data) GMemory::Free(p->data);
            p->data = 0;
        }
        p = *array;
        if (p) { p->Clear(); GMemory::Free(p); }
        *array = 0;
    }
}

// From src/ThirdParty_Scaleform/0x0094D2A0_FUN_0094D2A0.cpp
// FUNCTION: 0x0094D2A0
void Unknown94D2A0::FUN_0094D2A0(bool value)
{
    if (value)
        unk8C |= 4;
    else
        unk8C &= 0xfffb;
}

// From src/ThirdParty_Scaleform/0x0094D3A0_FUN_0094D3A0.cpp
// FUNCTION: 0x0094D3A0
Thing* Thing::FUN_0094D3A0(int* p, void* value, unsigned char flag) {
    int* q = (int*)*p;
    ref = q;
    ++q[3];
    inner.FUN_00982A50(value);
    unk14 = 0;
    unk18 = flag;
    return this;
}

// From src/ThirdParty_Scaleform/0x0094D400_FUN_0094D400.cpp
// FUNCTION: 0x0094D400
int ScaleformOwner::FUN_0094D400(void* p) {
    if (!unk24) return 0;
    return unk24->f5c()->FUN_00934930(p, 0);
}

// From src/ThirdParty_Scaleform/0x0094D510_FUN_0094D510.cpp
// FUNCTION: 0x0094D510
void LinkHolder::FUN_0094D510(int* link) {
    int* node = unkB14;
    if (node == 0) {
        unkB14 = link;
        return;
    }
    while (*node != 0)
        node = (int*)*node;
    *node = (int)link;
}
