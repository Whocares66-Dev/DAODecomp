namespace std {
class wstring {
public:
    char pad0[0x14];
    int length;
    char pad1[4];
    void operator=(const wstring& s);
};
}

extern std::wstring g_emptyString;

class GdaTables {
public:
    static void* GetAnimNameOrEmpty(unsigned int animId);
};

class AnimBase {
public:
    char pad0[0x120];
    std::wstring currentAnimName;
    int currentAnimId;
    int nextAnimId;
    int previousAnimId;
    float speed;
    float blend;
    char pad2[0x1D0 - 0x150];
    std::wstring previousRootTree;
    std::wstring currentRootTree;

    bool IsAnimationLooping(unsigned int animId);
    void* FindTreeNameForClip(void* clipName);
    void SetNextAnimationIfNotLooping(unsigned int animId);
    void PlayCurrentAnimation(float startOffset, bool startRootMotion);
    void SetCurrentAnimation(int animId, float speed, float blend, float startOffset, void* name, void* treeName, bool startRootMotion);
};

// FUNCTION: 0x00A5FCC0
void AnimBase::SetCurrentAnimation(int animId, float speed, float blend, float startOffset, void* name, void* treeName, bool startRootMotion)
{
    if (IsAnimationLooping(animId)) {
        nextAnimId = animId;
    }
    previousAnimId = currentAnimId;
    previousRootTree = currentRootTree;
    currentAnimId = animId;
    currentAnimName = g_emptyString;
    if (((std::wstring*)name)->length == 0 && currentAnimId != 0) {
        currentAnimName = *(std::wstring*)GdaTables::GetAnimNameOrEmpty(currentAnimId);
    } else {
        currentAnimName = *(std::wstring*)name;
    }
    if (((std::wstring*)treeName)->length == 0) {
        currentRootTree = g_emptyString;
        void* found = FindTreeNameForClip(&currentAnimName);
        if (found != 0) {
            currentRootTree = *(std::wstring*)found;
        }
    } else {
        currentRootTree = *(std::wstring*)treeName;
    }
    this->speed = speed;
    this->blend = blend;
    SetNextAnimationIfNotLooping(animId);
    PlayCurrentAnimation(startOffset, startRootMotion);
}
