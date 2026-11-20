#include <new>
class GASValue {
public:
    unsigned char type; int pad[3];
    __declspec(nothrow) GASValue(int*);
    __declspec(nothrow) void FUN_00983360();
};
class GASObjectInterface {
public:
    virtual ~GASObjectInterface();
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
            FUN_009202F0(original, DAT_00B54008[i].name, new (&storage) GASValue(DAT_00B54008[i].function), &ctx);
            if (((GASValue*)&storage)->type >= 5) ((GASValue*)&storage)->FUN_00983360();
            ++i;
        } while (DAT_00B54008[i].name);
    }
}







