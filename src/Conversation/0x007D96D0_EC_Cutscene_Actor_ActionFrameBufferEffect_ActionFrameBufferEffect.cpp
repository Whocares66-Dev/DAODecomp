namespace Renderer {
class FrameBufferEffect {
public:
    virtual ~FrameBufferEffect();
};
class FrameBufferResource;
}

class Core {
public:
    template <class T>
    void VectorRemoveValue(T* value);
};

extern Core g_screenFrameBufferEffects;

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
    virtual void vf0C();
    virtual void vf10();
    virtual void CollectDependencies(void* actorList);
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    int pad[(0x28 - 0x04) / 4];
};

class ActionFrameBufferEffect : public Action {
public:
    virtual ~ActionFrameBufferEffect();
    virtual void Update(float dt, float tLocal);
    virtual void Reset();
    Renderer::FrameBufferEffect* effect;
    Renderer::FrameBufferResource* timeResource;
    unsigned char addedToScreenList;
    std::vector<void*> unk34;
    std::vector<void*> unk44;
};
}
}
}

// FUNCTION: 0x007D96D0
EC::Cutscene::Actor::ActionFrameBufferEffect::~ActionFrameBufferEffect()
{
    void* e = effect;
    g_screenFrameBufferEffects.VectorRemoveValue<void*>(&e);
    if (effect) {
        delete effect;
    }
}
