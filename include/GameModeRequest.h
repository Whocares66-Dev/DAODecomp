#pragma once
#include "GameModeData.h"

class GameModeRequest
{
  public:
    GameModeRequest() : mode(-1), filedInMode(-1), force(0), data(0)
    {
    }
    void FreeData();
    int mode;           // +0x0
    int filedInMode;    // +0x4
    int force;          // +0x8
    GameModeData *data; // +0xC own, 2 files; also: void* data (used, 2 files), ?
                        // data (used, 1 files)
};
