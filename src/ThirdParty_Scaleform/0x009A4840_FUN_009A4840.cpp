#include "GASObjectInterface.h"  // verified class header (tools/adopt.py)
class Ctx;
extern "C" {
void __fastcall FUN_009202F0(GASObjectInterface*, void*, Ctx*, const char*, GASValue*, void*) throw();
GASValue* __fastcall FUN_00982C30(GASValue*, void*, int*) throw();
void __fastcall FUN_00983360(GASValue*) throw();
typedef GASValue* (__thiscall *ValueConstructor)(GASValue*, int*);
typedef void (__thiscall *MemberSetter)(GASObjectInterface*, Ctx*, const char*, GASValue*, void*);
}
class GASObject {
public:
    virtual ~GASObject() throw();
    virtual void vf00();
    int pad0[3];
};
class GASFunctionObject : public GASObject, public GASObjectInterface {
public:
    GASFunctionObject(int);
    virtual ~GASFunctionObject() throw();
    virtual void vf3(); virtual void vf4(); virtual void vf5(); virtual void vf6();
    virtual void vf7(); virtual void vf8(); virtual void vf9(); virtual void vf10();
    virtual void vf11(); virtual void vf12();
    virtual bool vf13(GASEnvironment*, char*, GASValue*);
    virtual void vf15();
    int pad10[6];
};
class GASCFunctionObject : public GASFunctionObject {
public:
    GASCFunctionObject(int*) throw();
    int* field_30;
    virtual ~GASCFunctionObject() throw();
    virtual void vf18(); virtual void vf1C(); virtual void vf20(); virtual void vf24();
    virtual void vf28(); virtual void vf2C(); virtual void vf30(); virtual void* GetCurrentScene(); virtual void vf00();
};
class GASAsBroadcasterCtorFunction : public GASCFunctionObject {
public:
    GASAsBroadcasterCtorFunction(Ctx*);
    virtual ~GASAsBroadcasterCtorFunction() throw();
};
struct Entry { const char* name; int* function; };
extern Entry DAT_00B4FF74[];
extern int FUN_009A46A0;
// Registers the broadcaster's built-in functions.
// FUNCTION: 0x009A4840
GASAsBroadcasterCtorFunction::GASAsBroadcasterCtorFunction(Ctx* ctx) : GASCFunctionObject(&FUN_009A46A0)
{

    int i = 0;
    if (DAT_00B4FF74[i].name) {
    Ctx* original = ctx;
    do {
        int storage[4];
        GASValue* value = (GASValue*)storage;
        ((MemberSetter)FUN_009202F0)(this, original, DAT_00B4FF74[i].name, ((ValueConstructor)FUN_00982C30)(value, DAT_00B4FF74[i].function), ((*(unsigned char*)&ctx = 7), &ctx));
        if ((unsigned char)value->type >= 5) FUN_00983360(value);
        ++i;
    } while (DAT_00B4FF74[i].name);
    }
}





