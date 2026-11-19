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
    virtual void unk00();
    void SwapTreesIfOutOfOrder(std::wstring* param_1, std::wstring* param_2);
};

class MovementAnimController {
public:
    char pad0[0x10];
    AnimBase* animBase;
    char pad1[0x54 - 0x14];
    int mode;
    char pad2[0x6c - 0x58];
    bool combat;
    char pad3[0x140 - 0x6d];
    std::wstring movementTreeName;
    std::wstring combatTreeName;
    std::wstring* currentTreeName;

    void ZeroTreeWeights();
    void StopLeafClips();
    void ActivateTree();
    void ApplyModeWeights();
    void SetMode(int mode, unsigned int offset);
    void SetCombat(bool combat);
};

// FUNCTION: 0x00A6BE40
void MovementAnimController::SetCombat(bool combat)
{
    std::wstring* pwVar1;
    std::wstring* pwVar3;
    if (this->combat == combat) {
        return;
    }
    if (movementTreeName.pad[5] == 0) {
        return;
    }
    if (combatTreeName.pad[5] == 0) {
        return;
    }
    bool bVar2 = false;
    if (mode != 1) {
        ZeroTreeWeights();
        bVar2 = true;
    }
    StopLeafClips();
    if (!combat) {
        pwVar1 = &movementTreeName;
        animBase->SwapTreesIfOutOfOrder(pwVar1, &combatTreeName);
    } else {
        pwVar1 = &combatTreeName;
        animBase->SwapTreesIfOutOfOrder(pwVar1, &movementTreeName);
    }
    currentTreeName = pwVar1;
    this->combat = combat;
    if (combat) {
        switch (mode) {
        case 4:
            SetMode(2, 0);
            break;
        case 8:
        case 0x10:
            SetMode(1, 0);
            break;
        }
    }
    if (bVar2) {
        ActivateTree();
        ApplyModeWeights();
    }
}
