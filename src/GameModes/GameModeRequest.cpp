#include "GameModeRequest.h"

// From src/GameModes/0x0063FF10_GameModeRequest_FreeData.cpp
// FUNCTION: 0x0063FF10
void GameModeRequest::FreeData()
{
    if (data)
    {
        data->FreeContents();
        if (data)
        {
            delete data;
            data = 0;
        }
    }
}
