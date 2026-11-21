#include <xmmintrin.h>

struct __declspec(align(16)) Vec4 {
    float x, y, z, w;
};

static __forceinline Vec4 operator+(const Vec4& a, const Vec4& b)
{
    Vec4 r;
    *(__m128*)&r = _mm_add_ps(*(const __m128*)&a, *(const __m128*)&b);
    return r;
}

static __forceinline Vec4 operator-(const Vec4& a, const Vec4& b)
{
    Vec4 r;
    *(__m128*)&r = _mm_sub_ps(*(const __m128*)&a, *(const __m128*)&b);
    return r;
}

namespace EC {
namespace Cutscene {
class Actor {
public:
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
    };

    class ActionSnapToWalkmesh : public Action {
    public:
        virtual void Update(float dt, float tLocal);
    };

    Vec4 GetPosition();
    float* GetStageLocalPosition(float* out);
    void SetStagePlace(const Vec4* localPosition, int flag);
    bool SnapToWalkmesh(float* position);

    int pad0[0x90 / 4];
    Vec4 basePosition;
};
}
}

static __forceinline void Place(EC::Cutscene::Actor* a, const Vec4& v, int flag)
{
    a->SetStagePlace(&v, flag);
}

// FUNCTION: 0x007DCD50
void EC::Cutscene::Actor::ActionSnapToWalkmesh::Update(float dt, float tLocal)
{
    Vec4 base, stage, delta;
    {
        Vec4 pos = actor->GetPosition();
        if (!actor->SnapToWalkmesh(&pos.x))
            return;

        base.x = actor->basePosition.x;
        base.y = actor->basePosition.y;
        base.z = actor->basePosition.z;
        actor->GetStageLocalPosition(&stage.x);
        delta = pos - actor->GetPosition();
    }

    Place(actor, base + delta, 1);
    Place(actor, stage + delta, 0);
}
