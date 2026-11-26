#include "NxMat34.h"  // verified class header (tools/adopt.py)


extern bool g_physicsReportErrors;

namespace Physics {

class PhysicsNxActorBase {
public:
    virtual void v00() {}
    virtual void v04() {}
    virtual void v08() {}
    virtual void v0C() {}
    virtual void v10() {}
    virtual void v14() {}
    virtual void v18() {}
    virtual void v1C() {}
    virtual void v20() {}
    virtual void v24() {}
    virtual void v28() {}
    virtual void v2C() {}
    virtual void v30() {}
    virtual void v34() {}
    virtual void v38() {}
    virtual void v3C() {}
    virtual void v40() {}
    virtual void v44() {}
    virtual void v48() {}
    virtual void v4C() {}
    virtual void v50() {}
    virtual void v54() {}
    virtual void v58() {}
    virtual void v5C() {}
    virtual void v60() {}
    virtual void v64() {}
    virtual void v68() {}
    virtual void v6C() {}
    virtual void v70() {}
    virtual bool IsReportingSuppressed() { return false; }
};

template<class T>
class PhysicsNxActorVariableSet {
public:
    void MuteErrors();
    virtual ~PhysicsNxActorVariableSet() {}
    PhysicsNxActorBase* unk4;
    char pad8[0x31];
    char unk39;
};

}

// FUNCTION: 0x00838A20
template<>
void Physics::PhysicsNxActorVariableSet<NxMat34>::MuteErrors()
{
    if (!unk4->IsReportingSuppressed() && unk39 != 0) {
        g_physicsReportErrors = false;
    }
}
