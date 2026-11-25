// Candidate for 0x006C4AF0 CameraRig::SetCutscenePlayer. Check: python tools/daocheck.py <this file>

#include "CameraRig.h"
class CutscenePlayer;


// FUNCTION: 0x006C4AF0
void CameraRig::SetCutscenePlayer(CutscenePlayer* player)
{
    cutscenePlayer = player;
    AddBehaviour(4, 0);
    SetCollisionMode(0, true);
}
