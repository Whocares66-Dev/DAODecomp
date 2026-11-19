// Candidate for 0x006AB440 CCCreature::GetOrCreateSubActionProgress.

class SubActionProgress {
public:
    int pad0[6];  // size 0x18
    SubActionProgress();
};

class CCCreature {
public:
    int pad0[0xB64 / 4];
    SubActionProgress* subActionProgress;  // 0xB64
    SubActionProgress* GetOrCreateSubActionProgress();
};

// FUNCTION: 0x006AB440
SubActionProgress* CCCreature::GetOrCreateSubActionProgress()
{
    if (subActionProgress == 0)
    {
        subActionProgress = new SubActionProgress();
    }
    return subActionProgress;
}
