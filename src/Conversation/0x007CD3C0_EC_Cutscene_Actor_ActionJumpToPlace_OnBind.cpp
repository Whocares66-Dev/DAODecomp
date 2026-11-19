// Candidate for 0x007CD3C0 EC::Cutscene::Actor::ActionJumpToPlace::OnBind.

namespace EC {
namespace Cutscene {
namespace Actor {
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
    void* actor;
    bool firstFrame;
    void* curvesBegin;
    void* curvesEnd;
    void* curvesCap;
};

class ActionJumpToPlace : public Action {
public:
    virtual ~ActionJumpToPlace();
    virtual void Update(float dt, float tLocal);
    virtual void OnBind();
};
}
}
}

// FUNCTION: 0x007CD3C0
void EC::Cutscene::Actor::ActionJumpToPlace::OnBind()
{
    if (this->start <= 0.0f) {
        this->Update(0.0f, 0.0f);
    }
}
