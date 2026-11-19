namespace ECBase {
template <class T>
struct ECDynArray {
    void DeleteAll(bool freeStorage);
};
}

namespace std {
template <class T>
struct vector {
    int pad[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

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
    int pad[(0x28 - 0x04) / 4];
};

class ActionShake : public Action {
public:
    virtual ~ActionShake();
    virtual void Update(float dt, float tLocal);
    int pad28[(0x44 - 0x28) / 4];
    std::vector<void*> shakeList;
};
}
}
}

// FUNCTION: 0x007D9270
EC::Cutscene::Actor::ActionShake::~ActionShake()
{
    ((ECBase::ECDynArray<void*>*)&shakeList)->DeleteAll(false);
}
