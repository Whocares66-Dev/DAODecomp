// Candidate for 0x00A60B30 AnimBase::AddLodModelName.

struct AnimLodSlot {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    void FUN_0054B380(void* name);
};

class AnimBase {
public:
    char pad0[0x168];
    AnimLodSlot lods[1];
    void AddLodModelName(void* name, unsigned int level);
};

// FUNCTION: 0x00A60B30
void AnimBase::AddLodModelName(void* name, unsigned int level)
{
    lods[level].FUN_0054B380(name);
}
