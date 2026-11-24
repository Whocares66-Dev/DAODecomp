// Candidate for 0x00718730 GameModeGUI::IsFinished. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Stub.h"

class GameMode {
public:
    virtual ~GameMode();
    int pad[0x80 / 4];
};

class GameModeGUI : public GameMode {
public:
    virtual unsigned char IsFinished();
    Stub closeSceneCompletely;
};

// FUNCTION: 0x00718730
unsigned char GameModeGUI::IsFinished()
{
    return closeSceneCompletely.GetByte_0xC();
}
