// Candidate for 0x006DC3A0 GameModeMovie::IsFinished. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class GameModeMovie {
public:
    int pad[0x84 / 4];
    bool playing;
    bool IsFinished();
};

// FUNCTION: 0x006DC3A0
bool GameModeMovie::IsFinished()
{
    return playing == false;
}
