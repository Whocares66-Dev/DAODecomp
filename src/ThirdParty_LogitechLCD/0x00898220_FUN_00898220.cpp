// FLAGS: /O2 /Ob1 /Oy /GS /EHa /Gy /GF /MT /GR
class CEzLcd;

class CLCDManager {
public:
    CLCDManager();
    virtual ~CLCDManager();
    int pad04[0x6c / 4];
};

class CEzLcdPage : public CLCDManager {
public:
    CEzLcdPage(CEzLcd* parent, int width, int height);
    virtual ~CEzLcdPage();

    CEzLcd* unk70;
    int unk74, unk78;
    int buttonState[4];
    int previousButtonState[4];
};

// Initializes an LCD page and clears its current and previous button states.
// FUNCTION: 0x00898220
CEzLcdPage::CEzLcdPage(CEzLcd* parent, int width, int height)
{
    unk70 = parent;
    unk74 = width;
    unk78 = height;
    for (int i = 0; i < 4; ++i) {
        buttonState[i] = 0;
        previousButtonState[i] = 0;
    }
}

