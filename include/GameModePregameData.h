#pragma once
#include "GameModeData.h"

class PopupData;

class GameModePregameData : public GameModeData
{
  public:
    virtual void FreeContents(); // override slot 0, matched, 0x0064D180
    virtual GameModePregameData * vf18();          /* override slot 6, not yet matched */
    GameModePregameData(int sceneId, PopupData *popupData) : initialSceneId(sceneId), popup(popupData)
    {
    }
    int initialSceneId;
    PopupData *popup;
};
