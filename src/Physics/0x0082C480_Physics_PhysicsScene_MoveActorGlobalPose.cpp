// best attempt, score 4 (0 = match), Claude Haiku 5.5: NAME: 0x0082BEE0 library name Physics::PhysicsNxActorVariableSet<NxMat34>::PhysicsNxActorVariableSet<NxMat34> cannot be right because the callee is called as mov ecx,&s_nxMat34VariableSetPool; call (pool is this, returns the acquired set pointer in eax, is a VariableSetPool member, not a ctor); the matched file 0x0082BEE0 names it Physics_PhysicsNxActorVariableSet_NxMat34_Create. All bytes match (0 bytes differ, score 4 = only the name reference). The matching shape: this in ebp, `__declspec(align(4)) unsigned char mute = muteActorPoseErrors;` after Acquire (the align(4) puts the spill byte at +0x14 as the original's; plain bool/unsigned char lands at +0x17), rep-copy of 9 floats, fld/fstp for d[9..11], tmp=v, vf04 + Release(&tmp) else push_back(&actor). Checks: 5.
namespace Multithreading {
class ScopedLock {
public:
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
    int unk0;
    int unk4;
};
}

namespace std {
template<class T> class vector {
public:
    int pad[3];
    void push_back(const T* v);
};
}

struct NxMatrix33 {
    float m[9];
};

struct NxMat34 {
    NxMatrix33 M;
    float t[3];
};

namespace Physics {
template<class T> class PhysicsNxActorVariableSet {
public:
    virtual void vf00();
    virtual void vf04();
    int actor;            // +4
    float mat[12];        // +8
    char unk38;           // +0x38
    unsigned char muteErrors;      // +0x39
};

template<class T> class VariableSetPool {
public:
    PhysicsNxActorVariableSet<T>* Acquire();
    void Release(PhysicsNxActorVariableSet<T>** slot);
};

class PhysicsScene {
public:
    char pad0[4];
    int mutex;                                   // +0x04
    char pad1[0xd0 - 8];
    bool unkD0;                                  // +0xd0
    char pad2[0x104 - 0xd1];
    std::vector<unsigned int> pendingSets;       // +0x104
    char pad3[0x188 - 0x104 - 12];
    unsigned char muteActorPoseErrors;           // +0x188
    static VariableSetPool<NxMat34> s_nxMat34VariableSetPool;
    void MoveActorGlobalPose(void* actor, const NxMat34* pose);
};
}

// FUNCTION: 0x0082C480
namespace Physics {
void PhysicsScene::MoveActorGlobalPose(void* actor, const NxMat34* pose)
{
    Multithreading::ScopedLock lock(&this->mutex, false);
    lock.Lock(-1);
    PhysicsNxActorVariableSet<NxMat34>* v = s_nxMat34VariableSetPool.Acquire();
    __declspec(align(4)) unsigned char mute = muteActorPoseErrors;
    PhysicsNxActorVariableSet<NxMat34>* tmp;
    const float* s = (const float*)pose;
    v->actor = (int)actor;
    float* d = v->mat;
    *(NxMatrix33*)d = *(const NxMatrix33*)s;
    d[9] = s[9];
    d[10] = s[10];
    d[11] = s[11];
    v->unk38 = 1;
    v->muteErrors = mute;
    tmp = v;
    if (unkD0 == false) {
        v->vf04();
        s_nxMat34VariableSetPool.Release(&tmp);
    } else {
        actor = v;
        pendingSets.push_back((const unsigned int*)&actor);
    }
}
}
