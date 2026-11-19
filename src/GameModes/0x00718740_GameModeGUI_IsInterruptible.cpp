// Candidate for 0x00718740 GameModeGUI::IsInterruptible. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct Stub {
    unsigned char GetByte_0xC();
};

class GameMode {
public:
    virtual ~GameMode();
    int pad[0x80 / 4];
};

class GameModeGUI : public GameMode {
public:
    virtual unsigned char IsInterruptible();
    Stub closeSceneCompletely;
};

// FUNCTION: 0x00718740
unsigned char GameModeGUI::IsInterruptible()
{
    unsigned char b = closeSceneCompletely.GetByte_0xC();
    return b ? 0 : 1;
}
