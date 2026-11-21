#pragma once

class CutscenePlayer {
public:
    CutscenePlayer(void* resourceName);
    ~CutscenePlayer();
    char pad0[0x94];
    int unk94;
    char pad1[0x250 - 0x98];
};

class GameModeData {
public:
    virtual void FreeContents();
    virtual ~GameModeData();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
};

class GameModeCutsceneData : public GameModeData {
public:
    virtual void FreeContents();  // override slot 0, matched, 0x00691F10
    virtual void vf08();  /* override slot 2, not yet matched */
    GameModeCutsceneData(CutscenePlayer* p) : player4(p) {}
    static void* Create(void* name);
    CutscenePlayer* player4;  // +0x4 own, 1 files; also: ? player4 (own, 1 files)
};

