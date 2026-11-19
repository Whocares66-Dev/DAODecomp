namespace EC {
namespace Cutscene {
class Actor {
public:
    void PlayOrUpdateAnimation(bool* playing, void* treeName, void* clipName, float clipTime, float weight);
    void AddAnimation(void* treeName, void* clipName, float time);
    void SetAnimationWeight(void* treeName, void* clipName, float weight);
    void SetAnimationTime(void* treeName, void* clipName, float clipTime);

    int actorId;
    int room;
    bool master;
};
}
}

// FUNCTION: 0x007CE330
void EC::Cutscene::Actor::PlayOrUpdateAnimation(bool* playing, void* treeName, void* clipName, float clipTime, float weight)
{
    if (*playing != false) {
        SetAnimationWeight(treeName, clipName, weight);
        SetAnimationTime(treeName, clipName, clipTime);
        return;
    }
    AddAnimation(treeName, clipName, clipTime);
    SetAnimationWeight(treeName, clipName, weight);
    *playing = true;
}
