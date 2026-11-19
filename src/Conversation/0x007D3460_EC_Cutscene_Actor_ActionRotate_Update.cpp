struct Quaternion {
    float x, y, z, w;
    static Quaternion* FromYawPitchRoll(Quaternion* out, float yaw, float pitch, float roll);
    static Quaternion* Multiply(Quaternion* out, const Quaternion& a, const Quaternion& b);
};

namespace EC {
namespace Cutscene {
namespace Actor {
class Actor {
public:
    char pad0[0xf0];
    Quaternion originOri;
    void SetStageLocalOrientation(float* orientation, int storeBase);
};

class Action {
public:
    virtual ~Action();
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    virtual void Stop();
    virtual void SetPaused();
    virtual void CollectDependencies(void* actorList);
    virtual void vf18();
    virtual void WantsSubsteps();
    virtual void OnBind();
    float EvalCurve(int curveIndex, float tLocal);
    float start;
    float stop;
    unsigned char type;
    unsigned char category;
    Actor* actor;
    bool firstFrame;
};

class ActionRotate : public Action {
public:
    virtual void Update(float dt, float tLocal);
};
}
}
}

// FUNCTION: 0x007D3460
void EC::Cutscene::Actor::ActionRotate::Update(float dt, float tLocal)
{
    float yaw = EvalCurve(0, tLocal);
    float pitch = EvalCurve(1, tLocal);
    float roll = EvalCurve(2, tLocal);
    Quaternion local;
    Quaternion r;
    actor->SetStageLocalOrientation((float*)Quaternion::Multiply(&r, actor->originOri, *Quaternion::FromYawPitchRoll(&local, yaw, pitch, roll)), 1);
}
