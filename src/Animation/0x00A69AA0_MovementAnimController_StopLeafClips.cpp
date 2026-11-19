// Candidate for 0x00A69AA0 MovementAnimController::StopLeafClips.

class AnimBase {
public:
    virtual void unk00(); virtual void unk04(); virtual void unk08(); virtual void unk0C();
    virtual void unk10(); virtual void unk14(); virtual void unk18(); virtual void unk1C();
    virtual void unk20(); virtual void unk24(); virtual void unk28(); virtual void unk2C();
    virtual void unk30(); virtual void unk34(); virtual void unk38(); virtual void unk3C();
    virtual void unk40(); virtual void unk44(); virtual void unk48(); virtual void unk4C();
    virtual void unk50(); virtual void unk54(); virtual void unk58(); virtual void unk5C();
    virtual void unk60(); virtual void unk64(); virtual void unk68(); virtual void unk6C();
    virtual void PlayLeafClipNames(const char* names);
};

class MovementAnimController {
public:
    char pad0[0x10];
    AnimBase* animBase;
    char pad1[0x68 - 0x14];
    float appliedPlayRate;
    bool combat;
    bool leafClipsRunning;
    bool active;
    char pad2[0x178 - 0x71];
    void* currentTreeName;
    static char s_leafNamesCombat[];
    static char s_leafNamesNonCombat[];
    void StopLeafClips();
};

// FUNCTION: 0x00A69AA0
void MovementAnimController::StopLeafClips()
{
    if (leafClipsRunning) {
        leafClipsRunning = false;
        const char* names = combat ? s_leafNamesCombat : s_leafNamesNonCombat;
        animBase->PlayLeafClipNames(names);
        appliedPlayRate = 0.0f;
    }
}
