// Candidate for 0x00694E70 CCObject::HasAnimation.

class AnimBase {
public:
    void* GetNodeById(int id);
};

class CCObject {
public:
    int pad0[0x55];
    AnimBase* animBase;
    bool HasAnimation(int id);
};

// FUNCTION: 0x00694E70
bool CCObject::HasAnimation(int id)
{
    bool result = false;
    if (animBase != 0) {
        result = animBase->GetNodeById(id) != 0;
    }
    return result;
}
