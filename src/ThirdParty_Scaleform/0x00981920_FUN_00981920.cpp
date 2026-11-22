#include "GASObjectInterface.h"  // verified class header (tools/adopt.py)
class GASObject {
public:
    virtual ~GASObject();
    virtual void vf00();
    int pad0[3];
};
class GASFunctionObject : public GASObject, public GASObjectInterface {
public:
    GASFunctionObject(int);
    virtual ~GASFunctionObject();
    int pad10[6];
};
class GASCFunctionObject : public GASFunctionObject {
public:
    GASCFunctionObject(int*);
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
    int* field_30;
    virtual ~GASCFunctionObject();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void* GetCurrentScene();
    virtual void vf00();
};

// FUNCTION: 0x00981920
GASCFunctionObject::GASCFunctionObject(int* param_1) : GASFunctionObject(0) {
    field_30 = param_1;
}
