namespace Physics {

class NxActor {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void GetGlobalPose(float* outMat34);  // slot 9 (+0x24)
};

void* __cdecl FromNxMat34(void* outMatrix, void* nxMat34);

class PhysicsActor {
public:
    void* GetGlobalPose(void* out);
private:
    int pad0[4];
public:
    NxActor** actorFirst;
    NxActor** actorLast;
};

}

namespace ECBase {
template <class T>
class ECDynArray {
public:
    static int s_default[1];
};
}

void __cdecl _invalid_parameter_noinfo();

// FUNCTION: 0x0081DD10
void* Physics::PhysicsActor::GetGlobalPose(void* out)
{
    int m[12];
    Physics::NxActor** p;
    int n = 0;
    if (actorFirst == 0 || (n = (int)((char*)actorLast - (char*)actorFirst) >> 2) == 0) {
        p = (Physics::NxActor**)&ECBase::ECDynArray<Physics::NxActor*>::s_default;
    } else {
        if (!((unsigned)n > 0)) {
            _invalid_parameter_noinfo();
        }
        p = actorFirst;
    }
    (*p)->GetGlobalPose((float*)m);
    FromNxMat34(out, m);
    return out;
}
