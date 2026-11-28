#include <windows.h>
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)

struct State
{
    char pad[12];
};
void __fastcall FUN_00980BF0(State *);
struct Holder
{
    int unk0;
    void FUN_00924F90();
};
void __fastcall FUN_00926390(void *);
class GASObject : public GRefCountBaseImpl, public GASObjectInterface
{
  public:
    virtual void vf1();
    virtual void vf2();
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
    Holder unk18;
    State unk1C;
    void *unk28;
    int unk2C;
    virtual ~GASObject() throw()
    {
        void *p = unk28;
        if (p)
        {
            FUN_00926390(p);
            GMemory::Free(p);
        }
        FUN_00980BF0(&unk1C);
        unk18.FUN_00924F90();
    }
};
struct GASValue;
template <class T> class GArrayDataBase
{
  public:
    T *data;
    unsigned size, capacity;
    void Clear();
    __forceinline ~GArrayDataBase() throw()
    {
        Clear();
    }
};
struct RefData
{
    int unk0, unk4;
    volatile LONG refs;
};
struct RefPtr
{
    RefData *p;
    static __forceinline void Release(RefData *q)
    {
        if (InterlockedExchangeAdd(&q->refs, -1) - 1 == 0)
            GMemory::Free(q);
    }
    __forceinline ~RefPtr() throw()
    {
        Release(p);
    }
};
class GASArrayObject : public GASObject
{
  public:
    virtual void vf1();
    virtual void vf2();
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
    void *unk30;
    GArrayDataBase<GASValue *> elements;
    RefPtr unk40;
    int unk44;
    void FUN_009B67F0(int);
    virtual ~GASArrayObject() throw();
};
// Clears the array and releases its resources.
// FUNCTION: 0x009B86C0
GASArrayObject::~GASArrayObject() throw()
{
    FUN_009B67F0(0);
}
