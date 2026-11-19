struct Vector3 {
    float x, y, z;
    static float ToAngle(const Vector3& v);
};

struct Quaternion {
    float x, y, z, w;
    static float* FromYawPitchRoll(Quaternion* out, float yaw, float pitch, float roll);
};

namespace EC {
namespace Cutscene {
class Actor {
public:
    char pad0[0x70];
    Vector3 travelSlope;
    void SetStageLocalOrientation(float* orientation, int storeBase);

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
        float start;
        float stop;
        unsigned char type;
        unsigned char category;
        unsigned short pad0E;
        Actor* actor;
        bool firstFrame;
        int curves0, curves1, curves2, curves3;
    };

    class ActionOrientationFollowsCurve : public Action {
    public:
        virtual void Update(float dt, float tLocal);
    };
};
}
}

// FUNCTION: 0x007CFD60
void EC::Cutscene::Actor::ActionOrientationFollowsCurve::Update(float dt, float tLocal)
{
    float angle = Vector3::ToAngle(this->actor->travelSlope);
    Quaternion q;
    this->actor->SetStageLocalOrientation(Quaternion::FromYawPitchRoll(&q, angle, 0.0f, 0.0f), 1);
}
