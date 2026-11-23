#pragma once
#include "GameModeData.h"

class PopupData {
public:
    ~PopupData();
};

class GameModePregameData : public GameModeData {
public:
    virtual void FreeContents();  // override slot 0, matched, 0x0064D180
    virtual int vf18();  /* override slot 6, not yet matched */
    int unk4;
    PopupData* popup;
};


