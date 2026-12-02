
struct Ref
{
    int pad[2];
    struct VTable
    {
        void *first;
        void(__fastcall *release)(Ref *, int);
    } *vt;
};
struct SourceValue
{
    void FUN_00939640(Ref **, int);
};
struct Source
{
    int pad[30];
    SourceValue *value;
};
struct Target
{
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0c();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1c();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2c();
    virtual void f30();
    virtual void f34();
    virtual void f38();
    virtual void f3c(SourceValue **, Ref *);
};
struct FUN_009A4120_Class
{
    int pad[4];
    Target target;
    void FUN_009A4120(Source *source);
};
// Passes a source value and its retrieved reference to the target.

struct State
{
    int pad[6];
    unsigned position;
    int count;
    char *FUN_00983430(unsigned);
};
struct RefThingCtor
{
    int FUN_00983240(int);
};
char *__fastcall FUN_00983430(State *, void *, unsigned);
void __fastcall FUN_00983360(void *);
// Processes the current entry and updates its state.

template <class T, class U> class GASPrototype
{
  public:
    GASPrototype(int *, int, int);
    int pad[3];
};
class GASAsBroadcaster
{
  public:
    int pad[4];
};
class GASAsBroadcasterProto : public GASPrototype<GASAsBroadcaster, int>, public GASAsBroadcaster
{
  public:
    static int vftable;
    static int vftable_at_10;
    GASAsBroadcasterProto(int *, int, int);
    void FUN_009AC430(int *, int *, int);
};

struct ScaleformNode
{
    int pad[4];
    void Add(int object, const char *key, int *value);
};
struct ScaleformWrapper
{
    int pad[4];
    void SetProperties(int object, int *values);
};

struct Argument
{
    char pad[0x78];
};
struct Value
{
    unsigned char type, pad1, pad2, pad3;
    int rest1, rest2, rest3;

    void FUN_00983360();
    double FUN_00983A20(Argument *);
};
struct ScaleformObject
{
    bool FUN_00920370(Argument *, const char *, Value *);
};
struct FUN_009A6860_Class
{
    char pad[0x10];
    ScaleformObject object;
    void FUN_009A6860(Argument *, double *);
};
// Reads position and size values and converts them to rectangle coordinates.

// From src/ThirdParty_Scaleform/0x009A4120_FUN_009A4120.cpp
// FUNCTION: 0x009A4120
void FUN_009A4120_Class::FUN_009A4120(Source *source)
{
    Ref *ref;
    source->value->FUN_00939640(&ref, 0x13);
    target.f3c(&source->value, ref);
    if (ref)
        ref->vt->release(ref, 0);
}

// From src/ThirdParty_Scaleform/0x009A5FE0_FUN_009A5FE0.cpp
// FUNCTION: 0x009A5FE0
void ScaleformWrapper::SetProperties(int object, int *values)
{
    ScaleformNode *target = (ScaleformNode *)((char *)this + 0x10);
    target->Add(object, "x", values);
    target->Add(object, "y", (int *)((char *)values + 0x10));
    target->Add(object, "width", (int *)((char *)values + 0x20));
    target->Add(object, "height", (int *)((char *)values + 0x30));
}
