// Candidate for 0x007CE990 EC::Cutscene::Actor::ActionAnimateFace::SetPaused. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace EC {
namespace Cutscene {
class Actor {
public:
    void GetFacialAnimationPlayer();

    class ActionAnimateFace {
    public:
        virtual ~ActionAnimateFace();
        virtual void Update(float dt, float tLocal);
        virtual void Reset();
        virtual void Stop();
        virtual void SetPaused(bool paused);

        float start;
        float stop;
        unsigned char type;
        unsigned char category;
        Actor* actor;
    };
};
}
}

// FUNCTION: 0x007CE990
void EC::Cutscene::Actor::ActionAnimateFace::SetPaused(bool paused)
{
    actor->GetFacialAnimationPlayer();
}
