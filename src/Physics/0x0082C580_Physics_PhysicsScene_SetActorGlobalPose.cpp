// best attempt, score 4 (0 = match), Claude Haiku 5.5: NAME: 0x0082BEE0 Physics::PhysicsNxActorVariableSet<NxMat34>::PhysicsNxActorVariableSet<NxMat34> cannot be right because the call is a pool method (ecx=pool, no stack args, returns the new PhysicsNxActorVariableSet*, a value not an object constructed in place); the matched file src/Physics/0x0082BEE0 is a free Create() returning a pointer, so the library name is a constructor name for a non-constructor; the candidate is otherwise 0 bytes differ (score 4, only the callee-name reference problem). Match recipe: NxMat34 struct with user operator= (M = o.M; t.x/y/z copies give rep movsd 9 + fld/fstp 3), v->pose = *param_2, PhysicsNxActorVariableSet* tmp = v declared after the copies (before the if), ScopedLock 8 bytes, and __declspec(align(4)) bool mute (the 4-byte alignment puts the spilled mute at esp+0x14 as the original does). Checks: 14.
namespace std {
template<class T> class vector {
public:
    void push_back(const T& v);
private:
    int pad[3];
};
}

namespace Multithreading {
class ScopedLock {
public:
    ScopedLock(void* mutex, bool lockNow);
    bool Lock(int timeout);
    ~ScopedLock();
private:
    int unk0;
    int unk4;
};
}

namespace Physics {
struct NxVec3 {
    float x;
    float y;
    float z;
};

struct NxMat33 {
    float m[9];
};

struct NxMat34 {
    NxMat33 M;
    NxVec3 t;
    NxMat34& operator=(const NxMat34& o) { M = o.M; t.x = o.t.x; t.y = o.t.y; t.z = o.t.z; return *this; }
};

class PhysicsNxActorVariableSet {
public:
    virtual void vf00();
    virtual void Destroy();
    int unk4;
    NxMat34 pose;
    bool unk38;
    bool muteErrors;
};

template<class T> class VariableSetPool {
public:
    PhysicsNxActorVariableSet* Acquire();
    void Release(PhysicsNxActorVariableSet** slot);
};

class PhysicsScene {
public:
    int pad0;
    int mutex[0xcc / 4];
    bool unkD0;
    char pad1[0x104 - 0xd1];
    std::vector<unsigned int> unk104;
    char pad2[0x188 - 0x110];
    bool muteActorPoseErrors;
    void SetActorGlobalPose(int* param_1, NxMat34* param_2);
    static VariableSetPool<PhysicsNxActorVariableSet> s_nxMat34VariableSetPool;
};
}

// FUNCTION: 0x0082C580
void Physics::PhysicsScene::SetActorGlobalPose(int* param_1, NxMat34* param_2)
{
    Multithreading::ScopedLock lock(mutex, false);
    lock.Lock(-1);
    PhysicsNxActorVariableSet* v = s_nxMat34VariableSetPool.Acquire();
    __declspec(align(4)) bool mute = muteActorPoseErrors;
    v->unk4 = (int)param_1;
    v->pose = *param_2;
    v->unk38 = false;
    v->muteErrors = mute;
    PhysicsNxActorVariableSet* tmp = v;
    if (!unkD0) {
        v->Destroy();
        s_nxMat34VariableSetPool.Release(&tmp);
    } else {
        param_1 = (int*)v;
        unk104.push_back(*(unsigned int*)&param_1);
    }
}
