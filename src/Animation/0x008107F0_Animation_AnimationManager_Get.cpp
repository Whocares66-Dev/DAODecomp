namespace Animation {
class AnimationManager {
public:
    AnimationManager();
    ~AnimationManager();
    void DeleteEventList() throw();
    int pad0[2];
    int count8;
    int pad1[(0xe0 - 0xc) / 4];
    int mutexE0;
    void ClearEvents(unsigned char which);
    static AnimationManager* Get();
};
}

// FUNCTION: 0x008107F0
Animation::AnimationManager* Animation::AnimationManager::Get()
{
    static Animation::AnimationManager s_instance;
    return &s_instance;
}
