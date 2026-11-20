// Candidate for 0x00A6A300 MovementAnimController::PlayTransition.

extern double g_minTurnAngleDegrees;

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
    virtual void unk50(); virtual void unk54();
    virtual bool PlayAnimationById(unsigned int animId, float speed, float startOffset, float stopOffset, float blend, void* extra, bool startRootMotion);
    virtual void unk5C(); virtual void unk60(); virtual void unk64(); virtual void unk68();
    virtual void unk6C(); virtual void unk70(); virtual void unk74(); virtual void unk78();
    virtual void unk7C(); virtual void unk80();
    virtual void SetBlendCurve(void* name, void* curve, bool fadeIn, void* extra);
    virtual void SetWeight(void* name, float weight, float blend, void* extra);

    char pad0[0x140 - 4];
    unsigned int nextAnimId;

    void* GetClipRootTreeName(int clipId);
    void* FindTreeNameForClip(void* clipName);
    float GetWeightById(int animId, void* treeName);
    float GetWeight(void* name, void* treeName);
    bool SetWeightById(unsigned int animId, float weight, float blendTime, void* extra);
    bool SetBlendCurveById(unsigned int animId, void* curve, int fadeIn, void* extra);
    void SetRootWeightById(int animId, float weight, float blend);
    void SetRootBlendCurveById(int animId, void* curve, bool fadeIn);
    void* FindBlendCurve(int idA, int idB, void* treeA, void* treeB);
    void SetCurrentAnimation(int animId, float speed, float blend, float startOffset, void* name, void* treeName, bool startRootMotion);
};

class MovementAnimController {
public:
    virtual ~MovementAnimController();
    char pad0[0x10 - 4];
    AnimBase* animBase;
    char pad1[0x50 - 0x14];
    float blend;
    char pad2[0x5C - 0x54];
    int transitionClip;

    static char s_paramMotion[];
    static char s_paramTransition[];
    static char s_paramRun[];
    static char s_paramWalk[];
    static char s_paramWalkBackward[];
    static char s_paramWalkForward[];

    void ActivateTree();
    void ClearTransition();
    void EndTransition();
    void PlayTransition(unsigned int param_1, float param_2);
};

// FUNCTION: 0x00A6A300
void MovementAnimController::PlayTransition(unsigned int param_1, float param_2)
{
    int animId = transitionClip;
    ClearTransition();
    void* pvVar2 = animBase->GetClipRootTreeName(param_1);
    void* pvVar3 = animBase->FindTreeNameForClip(s_paramTransition);
    bool bVar1 = false;
    if (pvVar3 == pvVar2) {
        bVar1 = animBase->PlayAnimationById(param_1, param_2, 0.0f, 1.0f, blend, 0, true);
    }
    if (!bVar1) {
        EndTransition();
    }
    else {
        double fVar5;
        double fVar6;
        void* curve;
        int idA;
        AnimBase* pAVar4 = animBase;
        transitionClip = param_1;
        unsigned int animId_00 = pAVar4->nextAnimId;
        fVar5 = pAVar4->GetWeightById(animId_00, 0);
        if (fVar5 > g_minTurnAngleDegrees) {
            {
                std::wstring wStack_60(L"");
                std::wstring wStack_7c(L"");
                animBase->SetCurrentAnimation(0, 1.0f, 2.5f, 0.0f, &wStack_7c, &wStack_60, true);
            }
            curve = animBase->FindBlendCurve(animId_00, param_1, 0, 0);
            if (curve != 0) {
                animBase->SetBlendCurveById(animId_00, curve, 0, 0);
                animBase->SetRootBlendCurveById(animId_00, curve, false);
                animBase->SetBlendCurveById(param_1, curve, 1, 0);
                ActivateTree();
                animBase->SetWeight(s_paramMotion, 0.0f, blend, 0);
                animBase->SetWeight(s_paramTransition, 1.0f, blend, 0);
                goto LAB_end;
            }
        }
        else {
            fVar5 = animBase->GetWeight(s_paramMotion, 0);
            if (fVar5 > g_minTurnAngleDegrees) {
                fVar5 = animBase->GetWeight(s_paramRun, 0);
                pAVar4 = animBase;
                if (fVar5 > g_minTurnAngleDegrees) {
                    curve = pAVar4->FindBlendCurve(0x46, param_1, 0, 0);
                }
                else {
                    fVar5 = pAVar4->GetWeight(s_paramWalk, 0);
                    if (!(fVar5 > g_minTurnAngleDegrees)) goto LAB_6b9;
                    fVar5 = animBase->GetWeight(s_paramWalkForward, 0);
                    fVar6 = animBase->GetWeight(s_paramWalkBackward, 0);
                    pAVar4 = animBase;
                    if (fVar5 > fVar6) {
                        curve = pAVar4->FindBlendCurve(0x38, param_1, 0, 0);
                    }
                    else {
                        curve = pAVar4->FindBlendCurve(0x37, param_1, 0, 0);
                    }
                }
                if (curve != 0) {
                    animBase->SetBlendCurveById(param_1, curve, 1, 0);
                    pAVar4 = animBase;
                    pAVar4->SetBlendCurve(s_paramTransition, curve, true, 0);
                    pAVar4 = animBase;
                    pAVar4->SetBlendCurve(s_paramMotion, curve, false, 0);
                    ActivateTree();
                    animBase->SetWeightById(animId_00, 0.0f, blend, 0);
                    animBase->SetRootWeightById(animId_00, 0.0f, blend);
                    {
                        std::wstring wStack_7c(L"");
                        std::wstring wStack_60(L"");
                        animBase->SetCurrentAnimation(0, 1.0f, 2.5f, 0.0f, &wStack_60, &wStack_7c, true);
                    }
                    goto LAB_end;
                }
            }
            else {
                if (animId != 0) {
                    curve = animBase->FindBlendCurve(animId, param_1, 0, 0);
                    if (curve != 0) {
                        animBase->SetBlendCurveById(param_1, curve, 1, 0);
                        animBase->SetBlendCurveById(animId, curve, 0, 0);
                        goto LAB_end;
                    }
                }
            }
        }
LAB_6b9:
        animBase->SetWeightById(animId_00, 0.0f, blend, 0);
        animBase->SetRootWeightById(animId_00, 0.0f, blend);
        {
            std::wstring wStack_28(L"");
            std::wstring wStack_44(L"");
            animBase->SetCurrentAnimation(0, 1.0f, 2.5f, 0.0f, &wStack_44, &wStack_28, true);
        }
        ActivateTree();
        animBase->SetWeight(s_paramMotion, 0.0f, blend, 0);
        animBase->SetWeight(s_paramTransition, 1.0f, blend, 0);
    }
LAB_end:
    return;
}
