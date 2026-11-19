// Candidate for 0x007CD030 CutscenePlayer::SetStageAtCurrentLocation. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CutscenePlayer {
public:
    int pad0[70];
    char pad1;
    char pad2;
    char pad3;
    char pad4;
    char pad5;
    bool stageAtCurrentLocation;

    void SetStageAtCurrentLocation(bool value);
};

// FUNCTION: 0x007CD030
void CutscenePlayer::SetStageAtCurrentLocation(bool value)
{
    stageAtCurrentLocation = value;
}
