struct NxQuat { float x, y, z, w; };

extern char g_physicsReportErrors;

namespace Physics {

template<class T>
class PhysicsNxActorVariableSet {
public:
    PhysicsNxActorVariableSet() : unk4(0), unk18(0), unk19(0) {}
    virtual ~PhysicsNxActorVariableSet() {}
    void MuteErrors();
    int unk4;
    char pad8[0x10];
    char unk18;
    char unk19;
};

}

// FUNCTION: 0x008389E0
template<class T>
void Physics::PhysicsNxActorVariableSet<T>::MuteErrors()
{
    typedef char (__thiscall *VFn)(void*);
    void* obj = (void*)unk4;
    char r = ((*(VFn**)obj)[29])(obj);
    if (r == 0 && unk19 != 0) {
        g_physicsReportErrors = 0;
    }
}

void Physics_MuteErrorsInstance(Physics::PhysicsNxActorVariableSet<NxQuat>* p) { p->MuteErrors(); }
