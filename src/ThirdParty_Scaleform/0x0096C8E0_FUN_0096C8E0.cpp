#include "gfx/GRefCount.h"
#include "GASGlobalContext.h"   // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
class GASStringContext;
class GASObject;

class GASObject : public GRefCountBaseImpl, public GASObjectInterface
{
  public:
    int pad[6];
    GASObject(int) throw();
};
struct RefVTable
{
    void(__fastcall *unused)(void *, int);
    void(__fastcall *release)(void *, int);
};
struct RefObject
{
    int pad[2];
    RefVTable *vtable;
};
struct RefThing
{
    int *FUN_00419080();
};
struct GFxASCharacter
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual char *vf5c();
};
GASObject **__fastcall FUN_00939640(GASGlobalContext *, void *, GASObject **, int);
struct CounterPtr
{
    int *counter;
    __forceinline CounterPtr() : counter(0)
    {
    }
    __forceinline GFxASCharacter *Set(GFxASCharacter *character)
    {
        int *next = character ? ((RefThing *)character)->FUN_00419080() : 0;
        if (character)
        {
            int *old = counter;
            if (old && --*old == 0)
                GMemory::Free(old);
        }
        counter = next;
        return character;
    }
};
class GASMovieClipObject : public GASObject
{
  public:
    virtual ~GASMovieClipObject() throw();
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
    CounterPtr unk30;
    GFxASCharacter *unk34;
    GASMovieClipObject(GASGlobalContext *, GFxASCharacter *) throw();
    void FUN_0096A1D0(GASStringContext *, GASObject *);
};
void __fastcall FUN_00965B00(void *);
// Constructs the movie clip object, binds its character and initializes its
// prototype.
// FUNCTION: 0x0096C8E0
GASMovieClipObject::GASMovieClipObject(GASGlobalContext *context, GFxASCharacter *volatile input) throw() : GASObject(0)
{
    GFxASCharacter *character = input;
    unk34 = character;
    GFxASCharacter *saved = unk30.Set(character);
    FUN_00965B00(this);
    char *env = saved->vf5c();
    GASObject **prototype = ((GASObject * *(__thiscall *)(GASGlobalContext *, GASObject **, int))
                                 FUN_00939640)(context, (GASObject **)&input, 6);
    GASObjectInterface *iface = this;
    reinterpret_cast<GASMovieClipObject *>(iface)->FUN_0096A1D0((GASStringContext *)(env + 0x78), *prototype);
    GASObject *ref = (GASObject *)input;
    if (ref)
        ((RefObject *)ref)->vtable->release(ref, 0);
}
