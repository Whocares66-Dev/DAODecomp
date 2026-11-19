class MovementAnimController;

class MovementAnimController {
public:
    char pad0[0x180];
    MovementAnimController(int a);
    void LoadAppearance(int a, int b);
    void SetState(int state);
    void SetCombat(bool combat);
};

class MovementController {
public:
    char pad0[0x70];
    MovementAnimController* animationController;
    char pad1[0xec - 0x74];
    unsigned short appearanceType;
    char pad2[0xf0 - 0xee];
    int state;
    char pad3[0xf9 - 0xf4];
    bool combatSpeed;
    void PushAnimInput(void* position);
    void CreateAnimController(int a1, int a2, int a3);
};

class CRules {
public:
    int FindRow(unsigned int tableId, unsigned int key);
};

extern CRules* g_rules;

// FUNCTION: 0x00A639F0
void MovementController::CreateAnimController(int a1, int a2, int a3)
{
    if (animationController == 0) {
        animationController = new MovementAnimController(a2);
    }
    if (g_rules->FindRow(2, appearanceType) != -1) {
        animationController->LoadAppearance(appearanceType, a3);
        animationController->SetState(state);
        animationController->SetCombat(combatSpeed);
    }
    PushAnimInput((void*)a1);
}
