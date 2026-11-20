class CEzLcd {
public:
    char pad0[0x308];
    int buttonState[1];
    int ButtonIsPressed(int button);
};

// FUNCTION: 0x008974C0
int CEzLcd::ButtonIsPressed(int button)
{
    return buttonState[button];
}
