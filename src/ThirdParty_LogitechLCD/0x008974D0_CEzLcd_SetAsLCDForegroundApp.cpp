// Candidate for 0x008974D0 CEzLcd::SetAsLCDForegroundApp.

class CLCDOutput {
public:
    void SetAsForeground(int flag);
};

class CEzLcd {
public:
    char pad0[0x214];
    CLCDOutput lcdOutput;
    int SetAsLCDForegroundApp(int flag);
};

// FUNCTION: 0x008974D0
int CEzLcd::SetAsLCDForegroundApp(int flag)
{
    lcdOutput.SetAsForeground(flag);
    return 0;
}
