// Candidate for 0x00A69CF0 MovementAnimController::ZeroTreeWeights.

class AnimBase {
public:
    virtual void unk00(); virtual void unk04(); virtual void unk08(); virtual void unk0C();
    virtual void unk10(); virtual void unk14(); virtual void unk18(); virtual void unk1C();
    virtual void unk20(); virtual void unk24(); virtual void unk28(); virtual void unk2C();
    virtual void unk30(); virtual void unk34(); virtual void unk38(); virtual void unk3C();
    virtual void unk40(); virtual void unk44(); virtual void unk48(); virtual void unk4C();
    virtual void unk50(); virtual void unk54(); virtual void unk58(); virtual void unk5C();
    virtual void unk60(); virtual void unk64(); virtual void unk68(); virtual void unk6C();
    virtual void unk70(); virtual void unk74(); virtual void unk78(); virtual void unk7C();
    virtual void unk80(); virtual void unk84();
    virtual void SetTreeWeights(void* tree, float zero, float blend, int flag);
};

class MovementAnimController {
public:
    char pad0[0x10];
    AnimBase* animBase;
    char pad1[0x50 - 0x14];
    float blend;
    char pad2[0x178 - 0x54];
    void* currentTreeName;
    static char s_paramTransition[];
    static char s_paramMotion[];
    static char s_paramWalk[];
    static char s_paramWalkBackward[];
    static char s_paramWalkForward[];
    static char s_paramRun[];
    void ZeroTreeWeights();
};

// FUNCTION: 0x00A69CF0
void MovementAnimController::ZeroTreeWeights()
{
    animBase->SetTreeWeights(currentTreeName, 0.0f, blend, 0);
    animBase->SetTreeWeights(s_paramTransition, 0.0f, blend, 0);
    animBase->SetTreeWeights(s_paramMotion, 0.0f, blend, 0);
    animBase->SetTreeWeights(s_paramWalk, 0.0f, blend, 0);
    animBase->SetTreeWeights(s_paramWalkBackward, 0.0f, blend, 0);
    animBase->SetTreeWeights(s_paramWalkForward, 0.0f, blend, 0);
    animBase->SetTreeWeights(s_paramRun, 0.0f, blend, 0);
}
