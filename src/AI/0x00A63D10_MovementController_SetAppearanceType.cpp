class MovementAnimController {
public:
    void LoadAppearance(unsigned short appearanceType, int gender);
};

class MovementController {
public:
    char pad0[0x70];
    MovementAnimController* animationController;
    bool visible;
    char pad1[0xec - 0x75];
    unsigned short appearanceType;
    void HardStop();
    void SetAppearanceType(unsigned short appearanceType, int gender);
};

// FUNCTION: 0x00A63D10
void MovementController::SetAppearanceType(unsigned short appearanceType, int gender)
{
    if (appearanceType != this->appearanceType) {
        this->appearanceType = appearanceType;
        HardStop();
        if (visible != false) {
            MovementAnimController* anim = animationController;
            if (anim != 0) {
                anim->LoadAppearance(this->appearanceType, gender);
            }
        }
    }
}
