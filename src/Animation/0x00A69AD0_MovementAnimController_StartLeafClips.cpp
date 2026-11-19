// Candidate for 0x00A69AD0 MovementAnimController::StartLeafClips.

class AnimBase {
public:
    virtual void unk00(); virtual void unk04(); virtual void unk08(); virtual void unk0C();
    virtual void unk10(); virtual void unk14(); virtual void unk18(); virtual void unk1C();
    virtual void unk20(); virtual void unk24(); virtual void unk28(); virtual void unk2C();
    virtual void unk30(); virtual void unk34(); virtual void unk38(); virtual void unk3C();
    virtual void unk40(); virtual void unk44(); virtual void unk48(); virtual void unk4C();
    virtual void unk50(); virtual void unk54(); virtual void unk58(); virtual void unk5C();
    virtual void unk60(); virtual void unk64(); virtual void unk68();
    virtual void PlayLeafClipNames(const char* names, float rate, float start);
    float GetWeight(void* name, void* treeName);
};

class MovementAnimController {
public:
    char pad0[0x10];
    AnimBase* animBase;
    char pad1[0x64 - 0x14];
    float leafStartOffset;
    float appliedPlayRate;
    bool combat;
    bool leafClipsRunning;
    bool active;
    char pad2[0x178 - 0x71];
    void* currentTreeName;
    static char s_paramMotion[];
    static char s_leafNamesCombat[];
    static char s_leafNamesNonCombat[];
    void StartLeafClips(unsigned int offset);
};

// FUNCTION: 0x00A69AD0
void MovementAnimController::StartLeafClips(unsigned int offset)
{
    if (leafClipsRunning && !(animBase->GetWeight(s_paramMotion, 0) < 0.01f)) {
        return;
    }
    leafClipsRunning = true;
    const char* names = combat ? s_leafNamesCombat : s_leafNamesNonCombat;
    animBase->PlayLeafClipNames(names, 1.0f, (float)offset + leafStartOffset);
    leafStartOffset = 0.0f;
    appliedPlayRate = 1.0f;
}
