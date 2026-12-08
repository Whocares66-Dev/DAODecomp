#pragma once
class GameModeDialogData;
class GameModePregameData;
class GameModeLoadingData;
class GameModeCutsceneData;

class GameModeData
{
  public:
    GameModeData()
    {
    }
    virtual void FreeContents();
    virtual ~GameModeData()
    {
    }
    virtual GameModeCutsceneData * vf08();
    virtual GameModeDialogData * vf0C();
    virtual int vf10();
    virtual GameModeLoadingData * vf14();
    virtual GameModePregameData * vf18();
};
