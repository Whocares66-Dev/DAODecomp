// Candidate for 0x006C4AF0 CameraRig::SetCutscenePlayer. Check: python tools/daocheck.py <this file>

class CutscenePlayer;

class CameraRig {
public:
    char pad0[0x110];
    CutscenePlayer* cutscenePlayer;
    unsigned int AddBehaviour(int kind, int key);
    void SetCollisionMode(int mode, bool clearPullIn);
    void SetCutscenePlayer(CutscenePlayer* player);
};

// FUNCTION: 0x006C4AF0
void CameraRig::SetCutscenePlayer(CutscenePlayer* player)
{
    cutscenePlayer = player;
    AddBehaviour(4, 0);
    SetCollisionMode(0, true);
}
