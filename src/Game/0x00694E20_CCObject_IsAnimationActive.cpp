// Candidate for 0x00694E20 CCObject::IsAnimationActive.

class AnimBase {
public:
    float GetWeightById(int animId, void* treeName);
};

class CCObject {
public:
    int pad0[0x55];
    AnimBase* animBase;
    int IsAnimationActive(int row);
};

// FUNCTION: 0x00694E20
int CCObject::IsAnimationActive(int row)
{
    float w = animBase->GetWeightById(row, 0);
    if (w > 0.0f)
        return true;
    return false;
}
