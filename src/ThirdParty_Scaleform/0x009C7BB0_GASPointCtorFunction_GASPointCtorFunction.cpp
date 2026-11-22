#include <new>
#include "GASObjectInterface.h"  // verified class header (tools/adopt.py)
struct Value : GASValue {
    __declspec(nothrow) Value(int*);
    __declspec(nothrow) void FUN_00983360();
};
struct Obj {
    __declspec(nothrow) bool FUN_009202F0(void*, const char*, GASValue*, void*);
};
template<class T> class GRefCountBase {
public:
    virtual ~GRefCountBase();
    int pad[3];
};
class GASObject {};
class GASCFunctionObject : public GRefCountBase<GASObject>, public GASObjectInterface {
public:
    __declspec(nothrow) GASCFunctionObject(int*);
    virtual ~GASCFunctionObject();
    virtual void vf3(); virtual void vf4(); virtual void vf5();
    virtual void vf6(); virtual void vf7(); virtual void vf8();
    virtual void vf9(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual bool vf13(GASEnvironment*, char*, GASValue*);
    virtual void vf15();
};
class GASPointCtorFunction : public GASCFunctionObject {
public:
    GASPointCtorFunction(void*);
};
extern int FUN_009C7660;
struct GASPointMethod { const char* name; int* function; };
extern GASPointMethod DAT_00B54008[];
// FUNCTION: 0x009C7BB0
GASPointCtorFunction::GASPointCtorFunction(void* ctx) : GASCFunctionObject(&FUN_009C7660) {

    unsigned int i = 0;
    if (DAT_00B54008[0].name) {
        void* original = ctx;
        do {
            *(unsigned char*)&ctx = 7;
            struct { int a,b,c,d; } storage;
            ((Obj*)(GASObjectInterface*)this)->FUN_009202F0(original, DAT_00B54008[i].name, new (&storage) Value(DAT_00B54008[i].function), &ctx);
            if (((GASValue*)&storage)->type >= 5) ((Value*)&storage)->FUN_00983360();
            ++i;
        } while (DAT_00B54008[i].name);
    }
}







