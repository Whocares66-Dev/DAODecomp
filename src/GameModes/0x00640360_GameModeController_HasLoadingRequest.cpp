#include "GameModeRequest.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECDynArray.h"
namespace std {
}
class GameModeController {
public:
 int pad0[0x9c/4]; ECBase::ECDynArray<GameModeRequest> requestQueue;
 bool HasLoadingRequest();
};
// FUNCTION: 0x00640360
bool GameModeController::HasLoadingRequest() {
 bool result = false;
 for (unsigned i = 0; i < requestQueue.size(); ++i) {
  if (*reinterpret_cast<int*>(requestQueue[i].unk0) == 9) result = true;
 }
 return result;
}
