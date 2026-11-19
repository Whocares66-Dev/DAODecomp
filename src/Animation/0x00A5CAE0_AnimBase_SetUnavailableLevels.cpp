class AnimModelLods {
public:
    void ReleaseCurrentLodsInMask(unsigned int levelMask);
};

class AnimBase {
public:
    char pad0[0x18];
    AnimModelLods* modelLods;
    char pad1[0x15c - 0x1c];
    unsigned int unavailableLevels;
    void SetUnavailableLevels(unsigned int levels);
};

// FUNCTION: 0x00A5CAE0
void AnimBase::SetUnavailableLevels(unsigned int levels)
{
    if (unavailableLevels != levels) {
        if (modelLods != 0) {
            modelLods->ReleaseCurrentLodsInMask(levels);
        }
        unavailableLevels = levels;
    }
}
