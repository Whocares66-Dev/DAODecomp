// Candidate for 0x0062F260 CCParty::SetControlled.

#include "SmartData/Attribute.h"
#include "CGameObject.h"  // verified class header (tools/adopt.py)
#include "FocusCameraOnObject.h"  // verified class header (tools/adopt.py)
class CCPlayer {
public:
    void SetControlled(void* creature);
};

class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
    char pad0[0xd0];
    CCPlayer* player;
    char pad1[0x114 - 0xd4];
    void* gameModeController;
};

extern CClientExoApp* g_clientExoApp;

namespace Messages {
void Send(void* msg, void* controller);
}

struct FocusMessageScope {
    FocusCameraOnObject msg;
    __forceinline FocusMessageScope(unsigned int id) { msg.unk4 = id; }
};

class CCParty : public CGameObject {
public:
    void SetControlled(unsigned int id);
};

// FUNCTION: 0x0062F260
void CCParty::SetControlled(unsigned int id)
{
    CCPlayer* player = g_clientExoApp->player;
    if (player != 0) {
        void* creature = (void*)g_clientExoApp->GetObjectById(id);
        player->SetControlled(creature);
        if (g_clientExoApp != 0) {
            FocusMessageScope scope(id);
            FocusCameraOnObject& msg = scope.msg;
            void* controller = g_clientExoApp->gameModeController;
            Messages::Send(&msg, controller);
        }
    }
    this->vf64();
}
