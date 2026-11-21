#pragma once

class PopupData {
public:
    ~PopupData();
};

class GameModeData {
public:
    GameModeData();
    virtual void FreeContents();
    virtual ~GameModeData();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
};

class GameModePregameData : public GameModeData {
public:
    virtual void FreeContents();  // override slot 0, matched, 0x0064D180
    virtual void vf18();  /* override slot 6, not yet matched */
    int unk4;
    PopupData* popup;
};


