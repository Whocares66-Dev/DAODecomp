namespace Animation {
class AnimationManager {
public:
    virtual ~AnimationManager();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual double GetDelta(bool game);
    static AnimationManager* Get();
};
}

namespace GraphicsStructures {
class Object {
public:
    double GetFrameDelta();
private:
    int pad0[0x260 / 4];
    unsigned int flags;
    int pad1[(0x2E8 - 0x264) / 4];
    double animationSpeed;
};
}

// FUNCTION: 0x005502D0
double GraphicsStructures::Object::GetFrameDelta()
{
    Animation::AnimationManager* mgr = Animation::AnimationManager::Get();
    return mgr->GetDelta(!((flags >> 13) & 1)) * animationSpeed;
}
