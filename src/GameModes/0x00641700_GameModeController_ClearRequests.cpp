// Candidate for 0x00641700 GameModeController::ClearRequests. Check: python tools/daocheck.py <this file>

#include "GameModeRequest.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECDynArray.h"

__forceinline void GameModeRequest::FreeData() {
    if (data) {
        data->Slot0();
        if (data) {
            data->Slot1(1);
            data = 0;
        }
    }
}


class GameModeController {
public:
    char pad0[0x9c];
    ECBase::ECDynArray<GameModeRequest> requestQueue;
    void ClearRequests();
};

// FUNCTION: 0x00641700
void GameModeController::ClearRequests() {
    for (unsigned i = 0; i < requestQueue.size(); ++i) {
        requestQueue[i].FreeData();
    }
    requestQueue.Clear(false);
}
