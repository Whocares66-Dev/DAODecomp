namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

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
    virtual void SetWeight(const std::wstring& name, float weight, float blend, int zero);
};

struct MoveFlags {
    unsigned int forward : 1;
    unsigned int backward : 1;
    unsigned int unk2 : 2;
    unsigned int strafeLeft : 1;
    unsigned int strafeRight : 1;
};

class MovementAnimController {
public:
    char pad0[0x10];
    AnimBase* animBase;
    char pad1[0x40 - 0x14];
    unsigned int moveFlags;
    char pad2[0x4C - 0x44];
    float straightShare;
    float blend;
    char pad3[0x6C - 0x54];
    bool combat;
    char pad4[0x110 - 0x6D];
    int input[9];
    float speed;

    static std::wstring s_nameWalkForward;
    static std::wstring s_nameWalkForwardLeft;
    static std::wstring s_nameWalkForwardRight;
    static std::wstring s_nameWalkBackward;
    static std::wstring s_nameWalkBackwardLeft;
    static std::wstring s_nameWalkBackwardRight;
    static std::wstring s_paramWalk;
    static std::wstring s_paramRun;
    static std::wstring s_paramWalkBackward;
    static std::wstring s_paramWalkForward;

    bool IsBackward() const { return ((moveFlags >> 1) & 1) != 0; }
    bool IsLeft() const { return ((moveFlags >> 4) & 1) != 0; }
    bool IsRight() const { return ((moveFlags >> 5) & 1) != 0; }
    void UpdatePlayRate();
    void UpdateStrafeWeights(int dt);
};

// FUNCTION: 0x00A6B9B0
void MovementAnimController::UpdateStrafeWeights(int dt)
{
    if (animBase == 0) {
        return;
    }
    UpdatePlayRate();
    float side = 1.0f - straightShare;
    if (IsBackward()) {
        animBase->SetWeight(s_nameWalkBackward, straightShare, blend, 0);
        if (IsLeft()) {
            animBase->SetWeight(s_nameWalkBackwardLeft, side, blend, 0);
            animBase->SetWeight(s_nameWalkBackwardRight, 0.0f, blend, 0);
        } else if (IsRight()) {
            animBase->SetWeight(s_nameWalkBackwardLeft, 0.0f, blend, 0);
            animBase->SetWeight(s_nameWalkBackwardRight, side, blend, 0);
        } else {
            animBase->SetWeight(s_nameWalkBackwardLeft, 0.0f, blend, 0);
            animBase->SetWeight(s_nameWalkBackwardRight, 0.0f, blend, 0);
        }
    } else {
        animBase->SetWeight(s_nameWalkForward, straightShare, blend, 0);
        if (IsLeft()) {
            animBase->SetWeight(s_nameWalkForwardLeft, side, blend, 0);
            animBase->SetWeight(s_nameWalkForwardRight, 0.0f, blend, 0);
        } else if (IsRight()) {
            animBase->SetWeight(s_nameWalkForwardLeft, 0.0f, blend, 0);
            animBase->SetWeight(s_nameWalkForwardRight, side, blend, 0);
        } else {
            animBase->SetWeight(s_nameWalkForwardLeft, 0.0f, blend, 0);
            animBase->SetWeight(s_nameWalkForwardRight, 0.0f, blend, 0);
        }
    }
    animBase->SetWeight(s_paramWalk, 1.0f, blend, 0);
    animBase->SetWeight(s_paramRun, 0.0f, blend, 0);
    if (IsBackward()) {
        animBase->SetWeight(s_paramWalkBackward, 1.0f, blend, 0);
        animBase->SetWeight(s_paramWalkForward, 0.0f, blend, 0);
    } else {
        animBase->SetWeight(s_paramWalkForward, 1.0f, blend, 0);
        animBase->SetWeight(s_paramWalkBackward, 0.0f, blend, 0);
    }
    blend = 4.0f;
}
