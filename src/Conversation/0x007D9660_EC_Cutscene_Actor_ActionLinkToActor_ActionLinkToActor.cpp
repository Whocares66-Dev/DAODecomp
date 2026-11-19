namespace std {
struct wstring {
    ~wstring();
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
private:
    char pad0[0x28 - 0x04];
};

class ActionLinkToActor : public Action {
public:
    virtual ~ActionLinkToActor();
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    virtual void CollectDependencies(void* actorList);
    void Unlink();
private:
    int actorId;           // +0x28
    std::wstring name;     // +0x2c
};

// FUNCTION: 0x007D9660
ActionLinkToActor::~ActionLinkToActor()
{
    Unlink();
}

}
}
}
