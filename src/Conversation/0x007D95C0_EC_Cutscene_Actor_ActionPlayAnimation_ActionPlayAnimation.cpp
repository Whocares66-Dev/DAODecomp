namespace std {
struct wstring {
    int pad[7];
    ~wstring();
};
}

namespace Core {
struct PointerArray {
    int pad[2];
    void Free() throw();
    ~PointerArray() throw() { Free(); }
};
}

struct WStringArray {
    int pad[6];
    void Clear();
    ~WStringArray() { Clear(); }
};

namespace EC { namespace Cutscene { namespace Actor {
struct ActorPlayer {
    char pad0[0x15c];
    void* blendtreeName;
};

class Actor {
public:
    char pad0[0x150];
    ActorPlayer* player;
    void RemoveAnimation(void* treeName, void* clipName);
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
    float start;
    float stop;
    unsigned char type;
    unsigned char category;
    char pad0[2];
    Actor* actor;
    bool firstFrame;
    char pad1[3];
    int curves[4];
};

class ActionPlayAnimation : public Action {
public:
    virtual ~ActionPlayAnimation();
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    std::wstring name28;
    std::wstring name44;
    char pad2[0x70 - 0x60];
    Core::PointerArray arr70;
    WStringArray arr78;
};
}}}

// FUNCTION: 0x007D95C0
EC::Cutscene::Actor::ActionPlayAnimation::~ActionPlayAnimation()
{
    Actor* a = actor;
    a->RemoveAnimation(&a->player->blendtreeName, &name28);
}
