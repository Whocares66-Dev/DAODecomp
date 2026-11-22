#include "GRefCountBaseImpl.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

class GASEnvironment;

class RefObj {
public:
    int pad0[3];
    int unkC;
    void FUN_009802B0() throw();
};

struct EnvironmentData {
    char pad0[0x10];
    RefObj* ref;
};

struct GASValue {
    unsigned char type;
    RefObj* ref;
    int unk8, unkC;

    void FUN_00983360() throw();
    GASValue* FUN_00982A50(const GASValue*) throw();
    void FUN_00983480(const GASValue*) throw();
    RefObj** FUN_00983980(RefObj**, GASEnvironment*, int) const throw();
};

struct TempValue : GASValue {
    __forceinline TempValue(const EnvironmentData* strings) {
        type = 5;
        RefObj* node = strings->ref;
        ref = node;
        ++node->unkC;
        _ReadWriteBarrier();
    }
    __forceinline ~TempValue() throw() {
        if (type >= 5)
            FUN_00983360();
    }
};

struct GASObjectInterface {
    virtual ~GASObjectInterface() throw();
    virtual void vf1() throw();
    virtual int vf2() throw();
    virtual void vf3() throw();
    virtual void vf4() throw();
    virtual void vf5() throw();
    virtual void vf6() throw();
    virtual void vf7() throw();
    virtual void vf8() throw();
    virtual void vf9() throw();
    virtual void vf10() throw();
    virtual void vf11() throw();
    virtual void vf12() throw();
    virtual void vf13() throw();
    virtual void vf14() throw();
    virtual void vf15() throw();
    virtual void vf16() throw();
    virtual void vf17() throw();
    virtual bool vf18() throw();
    void* unk4;
};

template<class T> class GRefCountBase : public GRefCountBaseImpl {};

struct GASObject : GRefCountBase<GASObject>, GASObjectInterface {
    int unk18[6];
};

struct GASStringObject : GASObject {
    virtual void vfunction2(GASEnvironment*, GASValue*) throw();
};

class GASEnvironment {
public:
    int pad0[30];
    EnvironmentData* data;
};

struct GASFnCall {
    virtual ~GASFnCall();
    GASValue* result;
    GASObjectInterface* object;
    int unkC[3];
    GASEnvironment* env;
    int count;
    const GASValue* FUN_00983430(unsigned) const throw();
};

// Initializes a String receiver, or returns the first argument as a string.
// FUNCTION: 0x009B4AB0
void FUN_009B4AB0(const GASFnCall& args)
{
    if (args.object && args.object->vf2() == 8 && !args.object->vf18()) {
        GASObjectInterface* iface = args.object;
        GASStringObject* obj = static_cast<GASStringObject*>(iface);
        GASValue copy;
        copy.FUN_00982A50(args.count > 0 ? args.FUN_00983430(0) : &TempValue(args.env->data));
        obj->vfunction2(args.env, &copy);
        args.result->FUN_00983480(&copy);
        if (copy.type >= 5)
            copy.FUN_00983360();
    } else if (args.count == 0) {
        EnvironmentData* data = args.env->data;
        GASValue* result = args.result;
        if (result->type >= 5)
            result->FUN_00983360();
        result->type = 5;
        result->ref = data->ref;
        ++result->ref->unkC;
    } else {
        RefObj* str;
        RefObj** converted = args.FUN_00983430(0)->FUN_00983980(&str, args.env, -1);
        GASValue* result = args.result;
        if (result->type >= 5)
            result->FUN_00983360();
        result->type = 5;
        result->ref = *converted;
        ++result->ref->unkC;
        RefObj* node = str;
        if (--node->unkC == 0)
            node->FUN_009802B0();
    }
}
