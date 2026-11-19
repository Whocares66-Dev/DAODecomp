// Candidate for 0x005B6CD0 MusicController::SetIntensity. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class MusicController {
public:
    int pad0[0x22];
    float pendingStateDelay;
    float pendingState;
    bool SetIntensity(float state, float delay);
};

// FUNCTION: 0x005B6CD0
bool MusicController::SetIntensity(float state, float delay)
{
    this->pendingStateDelay = delay;
    this->pendingState = state;
    return false;
}
