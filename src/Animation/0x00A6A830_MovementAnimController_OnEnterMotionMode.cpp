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
    virtual void SetParamValue(void* param, float value, float blend, int flag);
    char pad0[0x140 - 4];
    unsigned int nextAnimId;
    bool SetWeightById(unsigned int animId, float weight, float blendTime, void* extra);
    void SetRootWeightById(int animId, float weight, float blend);
    void SetCurrentAnimation(int animId, float speed, float blend, float startOffset, void* name, void* treeName, bool startRootMotion);
};

class MovementAnimController {
public:
    char pad0[0x10];
    AnimBase* animBase;
    char pad1[0x50 - 0x14];
    float blend;
    char pad2[0x64 - 0x54];
    static char s_paramMotion[];
    static char s_paramTransition[];
    void StartLeafClips(unsigned int offset);
    void ClearTransition();
    void ActivateTree();
    void OnEnterMotionMode(int oldMode, unsigned int offset);
};

// FUNCTION: 0x00A6A830
void MovementAnimController::OnEnterMotionMode(int oldMode, unsigned int offset)
{
    StartLeafClips(offset);
    switch (oldMode) {
    case 1:
    case 4:
    case 8:
        blend = 4.0f;
        break;
    }
    ClearTransition();
    unsigned int animId = animBase->nextAnimId;
    animBase->SetWeightById(animId, 0.0f, blend, 0);
    animBase->SetRootWeightById(animId, 0.0f, blend);
    {
        std::wstring local_28(L"");
        std::wstring local_44(L"");
        animBase->SetCurrentAnimation(0, 1.0f, 2.5f, 0.0f, &local_44, &local_28, true);
    }
    ActivateTree();
    animBase->SetParamValue(s_paramMotion, 1.0f, blend, 0);
    animBase->SetParamValue(s_paramTransition, 0.0f, blend, 0);
}
