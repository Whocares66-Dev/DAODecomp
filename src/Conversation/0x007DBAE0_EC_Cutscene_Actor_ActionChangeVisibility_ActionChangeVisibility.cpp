namespace EC {
namespace Cutscene {
class Actor {
public:
    void SetVisible(bool visible);

    class Action {
    public:
        virtual ~Action();
        virtual void Update(float dt, float tLocal);
        virtual void Reset();
        float start;
        float stop;
        unsigned char type;
        unsigned char category;
        unsigned short pad0E;
        Actor* actor;
        bool firstFrame;
        int curves0, curves1, curves2, curves3;
    };

    class ActionChangeVisibility : public Action {
    public:
        virtual ~ActionChangeVisibility();
        virtual void Update(float dt, float tLocal);
        virtual void Reset();
        bool visible;
    };
};
}
}

// FUNCTION: 0x007DBAE0
EC::Cutscene::Actor::ActionChangeVisibility::~ActionChangeVisibility()
{
    this->Reset();
}
