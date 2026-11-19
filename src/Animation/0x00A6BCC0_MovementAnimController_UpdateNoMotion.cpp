// Candidate for 0x00A6BCC0 MovementAnimController::UpdateNoMotion.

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
    float GetWeight(void* name, void* treeName);
};

class MovementAnimController {
public:
    char pad0[0x10];
    AnimBase* animBase;
    char pad1[0x40 - 0x14];
    unsigned int moveFlags;
    char pad2[0x54 - 0x44];
    int mode;
    char pad3[0x6C - 0x58];
    bool combat;
    char pad4[0x6E - 0x6D];
    bool locked;
    char pad5[0x13C - 0x6F];
    int state;
    static char s_paramMotion[];

    void StopLeafClips();
    void DeactivateWhenFaded();
    void SetMode(int mode, unsigned int offset);
    void UpdateNoMotion();
};

// FUNCTION: 0x00A6BCC0
void MovementAnimController::UpdateNoMotion()
{
    if (mode == 2) {
        if (state == 3) {
            SetMode(8, 0);
        } else {
            SetMode(1, 0);
        }
        return;
    }
    else {
        if (mode == 4) {
            if (locked) {
                return;
            }
            SetMode(8, 0);
            return;
        }
        if (mode == 1) {
            if (!combat && (moveFlags & 0xc) != 0 && state == 4) {
                SetMode(0x10, 0);
                return;
            }
            DeactivateWhenFaded();
            return;
        }
        if (mode == 8) {
            float w = animBase->GetWeight(s_paramMotion, 0);
            if (w < 1e-6f) {
                StopLeafClips();
            }
            if (state != 0) {
                return;
            }
            SetMode(1, 0);
            return;
        }
        if (mode != 0x10) {
            return;
        }
        if (state != 0) {
            return;
        }
    }
    SetMode(1, 0);
}
