#pragma once

class CutscenePlayer {
public:
    bool SetStageByTag(void*);
    CutscenePlayer(void* resourceName);
    ~CutscenePlayer();
    char pad0[0x94];
    int unk94;
    char pad1[0x250 - 0x98];
};

#include "GameModeData.h"

class GameModeCutsceneData : public GameModeData {
public:
    virtual void FreeContents();  // override slot 0, matched, 0x00691F10
    virtual int vf08();  /* override slot 2, not yet matched */
    GameModeCutsceneData(CutscenePlayer* p) : player4(p) {}
    static void* Create(void* name);
    CutscenePlayer* player4;  // +0x4 own, 1 files; also: ? player4 (own, 1 files)
};

