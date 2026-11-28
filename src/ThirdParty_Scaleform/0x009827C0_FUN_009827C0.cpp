#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
struct State
{
    int a, b, c;
    ~State() throw();
};
void __fastcall FUN_00980BF0(State *);
inline State::~State() throw()
{
    FUN_00980BF0(this);
}
struct Holder
{
    int x;
    ~Holder() throw();
    void FUN_00924F90();
};
inline Holder::~Holder() throw()
{
    FUN_00924F90();
}
struct Table;
void __fastcall FUN_00926390(Table **);
struct Hash
{
    Table *table;
    void FUN_00924580(int);
};

struct GASObject : GRefCountBaseImpl, GASObjectInterface
{
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual bool vf13(GASEnvironment *, char *, GASValue *);
    virtual void vf15();
    virtual void vf18();
    virtual void vf19();
    Holder holder;
    State state;
    Hash *hash;
    int pad;
    virtual ~GASObject() throw();
};
inline GASObject::~GASObject() throw()
{
    Hash *p = hash;
    if (p)
    {
        FUN_00926390(&p->table);
        GMemory::Free(p);
    }
}
struct GASEnvironment;
template <class T, class U> struct GASPrototype : T
{
    virtual bool vf13(GASEnvironment *, char *, GASValue *);
    virtual void vf18();
    virtual void vf19();
    State state1;
    State state2;
    Hash *hash2;
    virtual ~GASPrototype() throw();
};
// Releases the prototype's owned tables and state.
// FUNCTION: 0x009827C0
template <> GASPrototype<GASObject, GASEnvironment>::~GASPrototype() throw()
{
    Hash *p = hash2;
    if (p)
    {
        p->FUN_00924580(0);
        if (p->table)
            GMemory::Free(p->table);
        GMemory::Free(p);
    }
}
