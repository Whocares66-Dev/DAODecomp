#include "SmartData/Attribute.h"
#include "CCObject.h"
#include "ResRef.h"  // verified class header (tools/adopt.py)
#include "GameModeDialogData.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"






class GameModeController {
public:
    void SetGameMode(int mode, int flag, void* dialog);
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
};

extern CClientExoApp* g_clientExoApp;




// FUNCTION: 0x006976B0
unsigned char CCObject::BeginConversation(unsigned int targetId, const ECBase::ECString* dialogName)
{
    if (active != 0) {
        if (ForScript_IsDead() == 0) {
            ECBase::ECString local;
            if (dialogName->size() == 0) {
                resRef.ToString(&local);
            } else {
                local = *dialogName;
            }
            unsigned int owner = CGameObject_data.Get();
            void* dlg = GameModeDialogData::Create(owner, targetId, &local, 0);
            if (dlg != 0) {
                GameModeController* ctrl = g_clientExoApp->gameModeController;
                ctrl->SetGameMode(4, 1, dlg);
                return 1;
            }
        }
    }
    return 0;
}
