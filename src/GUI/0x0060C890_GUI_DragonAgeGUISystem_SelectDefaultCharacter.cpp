class CCParty;
class Stub { public: bool GetByte_0xC(); };
class CCCreature {
public:
    char pad0[0x604];
    Stub isSummonedCreature;
    int GetSummonEffectObject();
};
class CClientExoApp {
public:
    CCParty* GetParty();
    int GetCreatureById(unsigned int id);
    int GetControlledCreatureId();
    int GetGameMode();
};
extern CClientExoApp* g_clientExoApp;

namespace GUI {
class DragonAgeGUISystem {
public:
    char pad0[0x1f4];
    unsigned int followerForGui;
    void SetSelectedChar(unsigned int creatureId);
    void SelectDefaultCharacter();
};
}

// FUNCTION: 0x0060C890
void GUI::DragonAgeGUISystem::SelectDefaultCharacter()
{
    if (followerForGui != 0xffffffff) {
        SetSelectedChar(followerForGui);
        followerForGui = 0xffffffff;
        return;
    }
    g_clientExoApp->GetParty();
    int id;
    if (g_clientExoApp == 0) {
        id = -1;
    } else {
        id = g_clientExoApp->GetControlledCreatureId();
    }
    CCCreature* c = (CCCreature*)g_clientExoApp->GetCreatureById(id);
    if (c != 0 && c->isSummonedCreature.GetByte_0xC()) {
        if (g_clientExoApp->GetGameMode() == 3) {
            int obj = c->GetSummonEffectObject();
            if (obj != -1) {
                id = obj;
            }
        }
    }
    SetSelectedChar(id);
}
