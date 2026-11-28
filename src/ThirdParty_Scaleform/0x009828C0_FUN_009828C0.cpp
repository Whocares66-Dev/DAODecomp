#include "GASEnvironment.h" // verified class header (tools/adopt.py)
struct GASObject
{
    virtual ~GASObject() throw()
    {
    }
    int unk4, unk8, unkC;
};

extern int DAT_00B4EB80;
template <class A, class B> struct GASPrototype : A, B
{
    virtual ~GASPrototype() throw()
    {
    }
    GASPrototype(int *p, int a, int b);
};
struct GASFunctionProto : GASPrototype<GASObject, GASEnvironment>
{
    int unk20, unk24, unk28;
    void FUN_009825D0(int *p, int *name, int a) throw();
    GASFunctionProto(int *p, int a, int b, char init);
};
// Constructs the function prototype and optionally initializes its methods.
// FUNCTION: 0x009828C0
GASFunctionProto::GASFunctionProto(int *p, int a, int b, char init) : GASPrototype<GASObject, GASEnvironment>(p, a, b)
{
    if (init)
        FUN_009825D0(p, &DAT_00B4EB80, a);
}
