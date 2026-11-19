// Candidate for 0x0088E690 InputModeGroup::SetAllowAllText.

class InputModeGroup {
public:
    char pad0[0x2c];
    bool allowAllText;
    void SetAllowAllText(bool value);
};

// FUNCTION: 0x0088E690
void InputModeGroup::SetAllowAllText(bool value)
{
    allowAllText = value;
}
