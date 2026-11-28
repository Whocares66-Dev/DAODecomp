#include "GASGlobalContext.h"
#include "GASEnvironment.h"
// This header carries a private, abbreviated environment declaration.
#define GASEnvironment GASObjectInterfaceEnvironment
#include "GASObjectInterface.h"
#undef GASEnvironment

class GASObject;
class GFxASCharacter;
struct GASStringContext;

struct GASRefVTable
{
    void(__thiscall *AddRef)(GASObject *);
    void(__fastcall *Release)(GASObject *, int);
};

class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface
{
  public:
    int pad18[6];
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
    virtual bool vf13(GASObjectInterfaceEnvironment *, char *, GASValue *);
    virtual void vf15();
    GASObject(int) throw();
    void vfunction16(GASStringContext *, GASObject *);
};

struct GASStringContext
{
    GASGlobalContext *global;
};
GASObject **__fastcall FUN_00939640(GASGlobalContext *, void *, GASObject **, unsigned);

template <class T> struct CharacterRef
{
    int *count;
    T *character;
    __forceinline CharacterRef()
    {
        count = 0;
        character = 0;
    }
};
class GASButtonObject : public GASObject
{
  public:
    CharacterRef<GFxASCharacter> unk30;
    GASButtonObject(GASEnvironment *) throw();
};

// Initializes an unbound button and installs the global button prototype.
// FUNCTION: 0x00970020
GASButtonObject::GASButtonObject(GASEnvironment *env) throw() : GASObject(0)
{
    GASStringContext *context = reinterpret_cast<GASStringContext *>(&env->unk78);
    typedef GASObject **(__thiscall * Lookup)(GASGlobalContext *, GASObject **, unsigned);
    ((Lookup)FUN_00939640)(context->global, (GASObject **)&env, 9);
    reinterpret_cast<GASObject *>(static_cast<GASObjectInterface *>(this))
        ->GASObject::vfunction16(context, (GASObject *)env);
    GASObject *prototype = (GASObject *)env;
    if (prototype)
        prototype->Release();
}
