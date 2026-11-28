#pragma once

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
    virtual int vf08();
    virtual int vf0C();
    virtual int vf10();
    virtual int vf14();
    virtual int vf18();
};
