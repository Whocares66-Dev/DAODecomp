
extern const wchar_t DAT_00B51770[];

template<class T, class E> class GASPrototype { public: GASPrototype(int*, int, int); int pad[3]; };
class GASMouse;
class GASEnvironment;
extern int DAT_00B52F74;
class GASMouseProto : public GASPrototype<GASMouse, GASEnvironment> {
public:
    static int vftable;
    static int vftable_at_10;
    GASMouseProto(int*, int, int);
    void FUN_009AC430(int*, int*, int);
};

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
struct FUN_009C2C90_Class {
    int pad[4]; Target target;
    void FUN_009C2C90(Source* source);
};
// Passes a source value and its retrieved reference to the target.

// From src/ThirdParty_Scaleform/0x009C0A50_GASMouseProto_GASMouseProto.cpp
// FUNCTION: 0x009C0A50
GASMouseProto::GASMouseProto(int* a, int b, int c)
    : GASPrototype<GASMouse, GASEnvironment>(a, b, c) {
    *(int*)this = (int)&GASMouseProto::vftable;
    *(int*)((char*)this + 0x10) = (int)&GASMouseProto::vftable_at_10;
    FUN_009AC430(a, &DAT_00B52F74, b);
}

// From src/ThirdParty_Scaleform/0x009C0BF0_FUN_009C0BF0.cpp
// FUNCTION: 0x009C0BF0
const wchar_t* __stdcall FUN_009C0BF0(int ignored) { return DAT_00B51770; }

// From src/ThirdParty_Scaleform/0x009C2C90_FUN_009C2C90.cpp
// FUNCTION: 0x009C2C90
void FUN_009C2C90_Class::FUN_009C2C90(Source* source) {
    Ref* ref;
    source->value->FUN_00939640(&ref, 0x14);
    target.f3c(&source->value, ref);
    if (ref) ref->vt->release(ref, 0);
}
