#include "GASObjectInterface.h"  // verified class header (tools/adopt.py)

template<class T> class GRefCountBase { public: virtual ~GRefCountBase() throw(); int pad[3]; };
class GASObject : public GRefCountBase<GASObject>, public GASObjectInterface {
public:
    GASObject(int);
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
    virtual bool vf13(GASEnvironment*, char*, GASValue*);
    virtual void vf15();
};
class GASFunctionObject : public GASObject { public: GASFunctionObject(int) throw(); virtual ~GASFunctionObject() throw(); int pad[6]; };
class GASCFunctionObject : public GASFunctionObject {
public:
    GASCFunctionObject(GASEnvironment* env, int unused, int* fn) throw();
    virtual ~GASCFunctionObject() throw();
    int* unk30;
};

// The verified header leaves the arguments of vf12 unspecified. This dispatch
// view supplies the four arguments used by the constructor at slot 0x30.
struct SetMemberDispatch {
    virtual void vf0();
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
    virtual void vf12(GASEnvironment*, char*, GASValue*, unsigned char*) throw();
};
// GASCFunctionObject constructor (env, unused, native fn): sets the function pointer, runs a 4-arg virtual on the interface subobject (slot 0x30), then releases and clears the ref at +0x14.
// FUNCTION: 0x00981890
GASCFunctionObject::GASCFunctionObject(GASEnvironment* env, int unused, int* fn) throw() : GASFunctionObject(0) {
    unk30 = fn;
    GASObjectInterface* oi = this;
    if (oi->unk4 == 0) {
        GASValue v;
        ((unsigned char*)&fn)[0] = 3;
        v.type = 10;
        reinterpret_cast<SetMemberDispatch*>(oi)->vf12(env, *reinterpret_cast<char**>(env) + 0x120, &v, (unsigned char*)&fn);
        if (v.type >= 5)
            v.FUN_00983360();
    }
    if (oi->unk4)
        oi->unk4->unk8->release(oi->unk4, 0);
    oi->unk4 = 0;
}
