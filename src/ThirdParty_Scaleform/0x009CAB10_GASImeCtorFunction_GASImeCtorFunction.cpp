#include <string.h>
#include "GRefCountBaseImpl.h"

struct Args;
typedef void (*NativeFunction)(Args*);

struct GASValue {
    unsigned char type;
    int data0, data1, data2;

    GASValue() {}
    explicit GASValue(NativeFunction);
    void FUN_00983360();
    ~GASValue() {
        if (type >= 5)
            FUN_00983360();
    }
};

struct RefObj {
    int pad0[3];
    int refs;
    void FUN_009802B0();
};

struct StringManager {
    RefObj* FUN_00980310(const char*, int, unsigned);
};

struct M10 {
    int pad0[0x22c / 4];
    StringManager strings;
};

template<class T> class GRefCountBase : public GRefCountBaseImpl {};

class GASGlobalContext : public GRefCountBase<GASGlobalContext> { public: M10 m10; };

struct Ctx {
    GASGlobalContext* global;
};

class GASObjectInterface {
public:
    virtual ~GASObjectInterface() throw();
    virtual void vf04();
    virtual void GetKind();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual bool vfunction13(Ctx*, RefObj**, GASValue*, unsigned char*);
    bool FUN_009202F0(Ctx*, const char*, const GASValue&, unsigned char*);
    void* unk4;
};

class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface {};
class GASFunctionObject : public GASObject {
    int pad18[6];
};

class GASCFunctionObject : public GASFunctionObject {
public:
    explicit GASCFunctionObject(NativeFunction) throw();
    NativeFunction unk30;
};

class GASImeCtorFunction : public GASCFunctionObject {
public:
    explicit GASImeCtorFunction(Ctx*) throw();
    virtual ~GASImeCtorFunction() throw();
};

void FUN_0099CDA0(Args*);
void FUN_009A4920(Ctx*, GASObjectInterface*);

struct MethodEntry { const char* name; NativeFunction fn; };
struct ConstantEntry { const char* name; int value; };
extern MethodEntry DAT_00B549F0[];
extern ConstantEntry DAT_00B549A8[];

// FUNCTION: 0x009CAB10
GASImeCtorFunction::GASImeCtorFunction(Ctx* ctx) throw()
    : GASCFunctionObject(FUN_0099CDA0)
{
    Ctx* saved = ctx;
    GASObjectInterface* obj = this;
    FUN_009A4920(ctx, obj);

    for (int i = 0; DAT_00B549F0[i].name; ++i) {
        unsigned char flags = 7;
        obj->FUN_009202F0(saved, DAT_00B549F0[i].name, GASValue(DAT_00B549F0[i].fn), &flags);
    }

    for (int i = 0; DAT_00B549A8[i].name; ++i) {
        const char* name = DAT_00B549A8[i].name;
        unsigned char flags = 7;
        GASValue value;
        value.type = 4;
        M10* manager = &saved->global->m10;
        value.data0 = DAT_00B549A8[i].value;

        RefObj* ref = manager->strings.FUN_00980310(name, (int)strlen(name), 0);
        ++ref->refs;
        obj->vfunction13(saved, &ref, &value, &flags);
        RefObj* node = ref;
        if (--node->refs == 0)
            node->FUN_009802B0();
    }
}


