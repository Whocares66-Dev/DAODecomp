// Candidate for 0x007D9040 EC::Cutscene::Actor::Action::~Action

namespace std {
template <class T>
class vector {
public:
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace ECBase {
template <class T>
class ECDynArray {
public:
    void DeleteAll(bool freeStorage);
};
}

namespace EC {
namespace Cutscene {
class Curve;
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
    char pad15[3];
    std::vector<Curve*> curves;
};
}
}
}

// FUNCTION: 0x007D9040
EC::Cutscene::Actor::Action::~Action()
{
    ((ECBase::ECDynArray<void*>*)&curves)->DeleteAll(false);
}
