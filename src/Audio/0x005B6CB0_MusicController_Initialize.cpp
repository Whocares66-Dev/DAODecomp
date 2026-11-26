// Candidate for 0x005B6CB0 MusicController::Initialize. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class MusicController {
public:
    int pad0[0x24];
    bool initialised;
    bool musicDisabled;
    bool Initialize(bool musicDisabled);
};

// FUNCTION: 0x005B6CB0
bool MusicController::Initialize(bool musicDisabled)
{
    this->musicDisabled = musicDisabled;
    this->initialised = true;
    return true;
}
