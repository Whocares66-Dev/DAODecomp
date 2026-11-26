
void FUN_009A4170(int first, int second);
void FUN_009A4200(int first, int second);

struct Ref {
    int pad[2];
    struct VTable { void* first; void (__fastcall *release)(Ref*, int); } *vt;
};
struct SourceValue {
    void FUN_00939640(Ref**, int);
};
struct Source { int pad[30]; SourceValue* value; };
struct Target {
    virtual void f00(); virtual void f04(); virtual void f08(); virtual void f0c();
    virtual void f10(); virtual void f14(); virtual void f18(); virtual void f1c();
    virtual void f20(); virtual void f24(); virtual void f28(); virtual void f2c();
    virtual void f30(); virtual void f34(); virtual void f38(); virtual void f3c(SourceValue**, Ref*);
};
struct FUN_009A4120_Class {
    int pad[4]; Target target;
    void FUN_009A4120(Source* source);
};
// Passes a source value and its retrieved reference to the target.

__forceinline void* operator new(unsigned, void* p) { return p; }
struct Ctx;
struct GASValue {
    unsigned char type; unsigned char pad1, pad2, pad3; int data[3];
    GASValue(int*) throw(); GASValue() {}
    void FUN_00983360() throw();

};
struct Obj { bool FUN_009202F0(Ctx*, const char*, const GASValue&, const bool&) throw(); };
struct Entry { const char* name; int* value; };
extern Entry DAT_00B4FF54[];
// Registers named function values from the table on the supplied object.

struct State { int pad[6]; unsigned position; int count; char* FUN_00983430(unsigned); };
struct RefThingCtor { int FUN_00983240(int); };
char* __fastcall FUN_00983430(State*, void*, unsigned);
void __fastcall FUN_00983360(void*);
void FUN_009A42A0(unsigned, int, int);
// Processes the current entry and updates its state.

template<class T, class U> class GASPrototype {
public:
    GASPrototype(int*, int, int);
    int pad[3];
};
class GASAsBroadcaster { public: int pad[4]; };
class GASAsBroadcasterProto : public GASPrototype<GASAsBroadcaster, int>, public GASAsBroadcaster {
public:
    static int vftable;
    static int vftable_at_10;
    GASAsBroadcasterProto(int*, int, int);
    void FUN_009AC430(int*, int*, int);
};

struct ScaleformNode { int pad[4]; void Add(int object, const char* key, int* value); };
struct ScaleformWrapper {
    int pad[4];
    void SetProperties(int object, int* values);
};

struct Argument { char pad[0x78]; };
struct Value {
 unsigned char type, pad1, pad2, pad3; int rest1, rest2, rest3;

 void FUN_00983360();
 double FUN_00983A20(Argument*);
};
struct ScaleformObject { bool FUN_00920370(Argument*, const char*, Value*); };
struct FUN_009A6860_Class {
 char pad[0x10]; ScaleformObject object;
 void FUN_009A6860(Argument*, double*);
};
// Reads position and size values and converts them to rectangle coordinates.

// From src/ThirdParty_Scaleform/0x009A4120_FUN_009A4120.cpp
// FUNCTION: 0x009A4120
void FUN_009A4120_Class::FUN_009A4120(Source* source) {
    Ref* ref;
    source->value->FUN_00939640(&ref, 0x13);
    target.f3c(&source->value, ref);
    if (ref) ref->vt->release(ref, 0);
}

// From src/ThirdParty_Scaleform/0x009A4170_FUN_009A4170.cpp
// FUNCTION: 0x009A4170
bool FUN_009A4170(Ctx* ctx, Obj* obj) {
    Obj* target = obj;
    if (!target) return false;
    for (int i = 0; DAT_00B4FF54[i].name; ++i) {

        GASValue value;
        target->FUN_009202F0(ctx, DAT_00B4FF54[i].name, *new (&value) GASValue(DAT_00B4FF54[i].value), true);
        if (value.type >= 5) value.FUN_00983360();
    }
    return true;
}

// From src/ThirdParty_Scaleform/0x009A4720_FUN_009A4720.cpp
// FUNCTION: 0x009A4720
void FUN_009A4720(State* p)
{
 if (p->count >= 1) {
  int v = ((RefThingCtor*)p->FUN_00983430(0))->FUN_00983240(p->position);
  FUN_009A42A0(p->position, ((int*)p)[2], v);
  char* t = (char*)((int*)p)[1];
  FUN_00983360(t);
  t[0] = 2; t[4] = 1;
 }
}

// From src/ThirdParty_Scaleform/0x009A4920_FUN_009A4920.cpp
// FUNCTION: 0x009A4920
// Forwards the same two arguments to both helper functions.
void FUN_009A4920(int first, int second)
{
    FUN_009A4170(first, second);
    FUN_009A4200(first, second);
}

// From src/ThirdParty_Scaleform/0x009A4D00_FUN_009A4D00.cpp
// FUNCTION: 0x009A4D00
GASAsBroadcasterProto::GASAsBroadcasterProto(int* p, int a, int b)
    : GASPrototype<GASAsBroadcaster, int>(p, a, b) {
    *(int*)this = (int)&GASAsBroadcasterProto::vftable;
    *(int*)((char*)this + 0x10) = (int)&GASAsBroadcasterProto::vftable_at_10;
    FUN_009AC430(p, (int*)0x00B4FF54, a);
}

// From src/ThirdParty_Scaleform/0x009A5FE0_FUN_009A5FE0.cpp
// FUNCTION: 0x009A5FE0
void ScaleformWrapper::SetProperties(int object, int* values) {
    ScaleformNode* target = (ScaleformNode*)((char*)this + 0x10);
    target->Add(object, "x", values);
    target->Add(object, "y", (int*)((char*)values + 0x10));
    target->Add(object, "width", (int*)((char*)values + 0x20));
    target->Add(object, "height", (int*)((char*)values + 0x30));
}

// From src/ThirdParty_Scaleform/0x009A6860_FUN_009A6860.cpp
// FUNCTION: 0x009A6860
void FUN_009A6860_Class::FUN_009A6860(Argument* arg, double* out) {
 Value values[4];
 values[0].type = 0; values[1].type = 0; values[2].type = 0; values[3].type = 0;
 object.FUN_00920370((Argument*)((char*)arg + 0x78), "x", &values[0]);
 object.FUN_00920370((Argument*)((char*)arg + 0x78), "y", &values[1]);
 object.FUN_00920370((Argument*)((char*)arg + 0x78), "width", &values[2]);
 object.FUN_00920370((Argument*)((char*)arg + 0x78), "height", &values[3]);
 volatile double w = values[2].FUN_00983A20(arg);
 double h = values[3].FUN_00983A20(arg);
 double x = values[0].FUN_00983A20(arg);
 double y = values[1].FUN_00983A20(arg);
 out[0] = x; out[1] = y; out[2] = w + x; out[3] = y + h;
 Value* p = values + 4; for (int i = 3; i >= 0; --i) { --p; if (p->type >= 5) p->FUN_00983360(); }
}
