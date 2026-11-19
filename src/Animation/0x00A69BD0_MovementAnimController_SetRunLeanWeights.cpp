class LeanController {
public:
    void Reset();
};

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
    virtual void SetNodeWeight(const void* name, float x, float y, int z);
};

class MovementAnimController {
public:
    char pad0[0x10];
    AnimBase* animBase;
    LeanController* lean;
    char pad1[0x40 - 0x18];
    unsigned int moveFlags;
    static char s_nameRunLeanRight[];
    static char s_nameRunLeanLeft[];
    void SetRunLeanWeights(float leanValue, float blend);
};

// FUNCTION: 0x00A69BD0
void MovementAnimController::SetRunLeanWeights(float leanValue, float blend)
{
    float a = 0.0f;
    float b = 0.0f;
    if (moveFlags & 0xc) {
        if (leanValue > 0.0f) {
            a = leanValue;
        } else if (leanValue < 0.0f) {
            b = -leanValue;
        }
    } else {
        lean->Reset();
    }
    animBase->SetNodeWeight(s_nameRunLeanRight, a, blend, 0);
    animBase->SetNodeWeight(s_nameRunLeanLeft, b, blend, 0);
}
