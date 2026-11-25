// Candidate for 0x005D5EA0 CClientExoApp::GetLoadingData.

#include "GameMode.h"
#include "GameModeController.h"
class GameModeLoadInfo {
public:
    char pad0[0x130];
    void* unk130;
};



#include "CClientExoApp.h"


// FUNCTION: 0x005D5EA0
void* CClientExoApp::GetLoadingData()
{
    GameMode* mode = (GameMode *)(gameModeController->modes);
    GameModeLoadInfo* info = (GameModeLoadInfo *)(mode->observers);
    if (info != 0) {
        return info->unk130;
    }
    return 0;
}
