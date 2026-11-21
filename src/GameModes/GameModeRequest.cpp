#include "../../include/GameModeRequest.h"

// From src/GameModes/0x0063FF10_GameModeRequest_FreeData.cpp
// FUNCTION: 0x0063FF10
void GameModeRequest::FreeData()
{
    if (data) {
        data->Slot0();
        if (data) {
            data->Slot1(1);
            data = 0;
        }
    }
}
