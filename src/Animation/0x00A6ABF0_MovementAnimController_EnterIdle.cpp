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
    virtual void unk88(std::wstring* name, float a, float b, int c);
    void SetCurrentAnimation(int animId, float speed, float blend, float startOffset,
                             std::wstring* name, std::wstring* treeName, bool startRootMotion);
    char pad0[0x13c - 4];
    int unk13C;
    int unk140;
};

class LeanController {
public:
    void Reset();
};

class MovementAnimController {
public:
    char pad0[0x10];
    AnimBase* animBase;
    LeanController* lean;
    char pad1[0x50 - 0x18];
    float blend;
    char pad2[0x178 - 0x54];
    std::wstring* currentTreeName;
    void EnterIdle();
    void DeactivateWhenFaded();
};

// FUNCTION: 0x00A6ABF0
void MovementAnimController::EnterIdle()
{
    if (lean) {
        lean->Reset();
    }
    if (animBase->unk13C == 0) {
        {
            std::wstring s1(L"");
            std::wstring s2(L"");
            animBase->SetCurrentAnimation(1, 1.0f, blend, 0.0f, &s2, &s1, true);
        }
        animBase->unk140 = 1;
    }
    animBase->unk88(currentTreeName, 0.0f, blend, 0);
    DeactivateWhenFaded();
}
