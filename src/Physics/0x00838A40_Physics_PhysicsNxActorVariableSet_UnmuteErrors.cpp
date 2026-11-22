#include "NxMat34.h"  // verified class header (tools/adopt.py)
extern unsigned char g_physicsReportErrors;



namespace Physics {

class PhysicsNxActorTarget;

template<class T>
class PhysicsNxActorVariableSet {
public:
    void UnmuteErrors();
    virtual ~PhysicsNxActorVariableSet() {}
    PhysicsNxActorTarget* unk4;
    char pad8[0x31];
    char unk39;
};

}

typedef char (__thiscall *Physics_VirtFn)(void* self);

// FUNCTION: 0x00838A40
template<class T>
void Physics::PhysicsNxActorVariableSet<T>::UnmuteErrors()
{
    if (!((Physics_VirtFn*)*(void**)this->unk4)[29](this->unk4) && this->unk39 != 0) {
        g_physicsReportErrors = 1;
    }
}

template void Physics::PhysicsNxActorVariableSet<NxMat34>::UnmuteErrors();
