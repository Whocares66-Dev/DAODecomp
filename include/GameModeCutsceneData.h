#pragma once

#include "CutscenePlayer.h"

#include "GameModeData.h"

class GameModeCutsceneData : public GameModeData
{
  public:
    virtual void FreeContents(); // override slot 0, matched, 0x00691F10
    virtual int vf08();          /* override slot 2, not yet matched */
    GameModeCutsceneData(CutscenePlayer *p) : player4(p)
    {
    }
    static void *Create(const ECBase::ECString *name); // 0x00692150: 0 when the cutscene fails to load (state 6)
    CutscenePlayer *player4;                           // +0x4 own, 1 files; also: ? player4 (own, 1 files)
};
