#include "GRefCountBaseImpl.h" // verified class header (tools/adopt.py)
// The interface header carries an older, one-field view of the environment.
#define GASEnvironment GASObjectInterfaceEnvironmentView
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
#undef GASEnvironment
#include "GASEnvironment.h" // verified class header (tools/adopt.py)

struct Holder
{
    int unk0;
    void FUN_00924F90();
};
void __fastcall FUN_00980BF0(void *);
void __fastcall FUN_00926390(void *);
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
    virtual bool vf13(GASObjectInterfaceEnvironmentView *, char *, GASValue *);
    virtual void vf15();
    Holder unk18;
    int unk1C[3];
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
struct GASExternalInterface : GASObject
{
};
struct GASBuffer
{
    void *data;
    void FUN_00924580(int);
};
template <class T, class E> struct GASPrototype : T
{
    virtual void vf2();
    virtual bool vf13(GASObjectInterfaceEnvironmentView *, char *, GASValue *);
    virtual void vf18();
    virtual void vf19();
    int unk30[3], unk3C[3];
    GASBuffer *unk48;
    virtual ~GASPrototype() throw();
};
// Releases the prototype's buffer and object state.
// FUNCTION: 0x009CBAD0 GASPrototype<GASExternalInterface,GASEnvironment>::~GASPrototype
template <class T, class E> GASPrototype<T, E>::~GASPrototype() throw()
{
    GASBuffer *buf = unk48;
    if (buf)
    {
        buf->FUN_00924580(0);
        if (buf->data)
            GMemory::Free(buf->data);
        GMemory::Free(buf);
    }
    FUN_00980BF0(&unk3C);
    FUN_00980BF0(&unk30);
}
template GASPrototype<GASExternalInterface, GASEnvironment>::~GASPrototype();
