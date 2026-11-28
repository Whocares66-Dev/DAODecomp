#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GFxASMouseListener.h" // verified class header (tools/adopt.py)
#include "GASObjectInterface.h" // verified class header (tools/adopt.py)
struct GASStringContext;
struct GFxMovieRoot;
struct GASFnCall;
typedef void (*NativeFunction)(GASFnCall &);

void FUN_009BE430(GASFnCall &);
void FUN_009BF730(GASFnCall &);

struct ScriptObjectInterface : GASObjectInterface
{
    bool FUN_009202F0(GASStringContext *, const char *, const GASValue &, const unsigned char &) throw();
};

struct GASFunctionObject : GRefCountBaseImpl, ScriptObjectInterface
{
    unsigned unk18[6];
    NativeFunction function;

    GASFunctionObject(NativeFunction) throw(); // 0x00981920
};

struct NativeValue : GASValue
{
    NativeValue(NativeFunction) throw(); // 0x00982C30
    __forceinline ~NativeValue() throw()
    {
        if (type >= 5)
            FUN_00983360();
    }
};

struct GFxMovieRoot
{
    char pad0[0x9c4];
    GFxASMouseListener *listener;
};

struct FUN_00980C80_owner
{
    GASCFunctionObject *unk0;
    void *unk4;
    unsigned char flags;

    void FUN_00980BA0(GASCFunctionObject *, unsigned char) throw();
    void FUN_00980E50(const FUN_00980C80_owner &) throw();
    void FUN_00980BF0() throw();

    __forceinline FUN_00980C80_owner(GASCFunctionObject *object, unsigned char flags) throw()
    {
        FUN_00980BA0(object, flags);
    }

    __forceinline ~FUN_00980C80_owner() throw()
    {
        FUN_00980BF0();
    }
};

struct Entry
{
    const char *name;
    NativeFunction function;
};

extern Entry DAT_00B52F9C[];

struct MouseArray : GArrayDataBase<void>
{
    __forceinline MouseArray() throw()
    {
        value = 0;
        size = 0;
        capacity = 0;
    }
};

struct GASMouseCtorFunction : GASFunctionObject, GFxASMouseListener
{
    MouseArray unk38;
    MouseArray unk44;
    FUN_00980C80_owner unk50;

    GASMouseCtorFunction(GASStringContext *, GFxMovieRoot *) throw();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf11();
    virtual void vf12();
    virtual bool vf13(GASEnvironment *, char *, GASValue *);
    virtual void vf15();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    // Releases both listener arrays; the callback slot goes with its member.
    virtual ~GASMouseCtorFunction() throw()
    {
        unk44.Clear();
        unk38.FUN_00924580(0);
        if (unk38.value)
            GMemory::Free(unk38.value);
    }
};

// Installs the mouse listener, registers the native methods, and stores the
// cursor callback.
// FUNCTION: 0x009C0160
GASMouseCtorFunction::GASMouseCtorFunction(GASStringContext *context, GFxMovieRoot *movie) throw()
    : GASFunctionObject(FUN_009BE430), unk38(), unk44(), unk50(0, 0)
{
    GASValue result;
    movie->listener = this;
    for (int i = 0; DAT_00B52F9C[i].name; ++i)
    {
        const unsigned char flags = 7;
        FUN_009202F0(context, DAT_00B52F9C[i].name, *new (&result) NativeValue(DAT_00B52F9C[i].function), flags);
        if (result.type >= 5)
            result.FUN_00983360();
    }
    GASValue storage;
    unk50.FUN_00980E50(
        *reinterpret_cast<FUN_00980C80_owner *>((new (&storage) NativeValue(FUN_009BF730))->FUN_00983020(&result, 0)));
    FUN_00980BF0(reinterpret_cast<State *>(&result));
    if (storage.type >= 5)
        storage.FUN_00983360();
}
