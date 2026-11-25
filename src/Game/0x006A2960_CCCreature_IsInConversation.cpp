#include "SmartData/Attribute.h"
// Candidate for 0x006A2960 CCCreature::IsInConversation.



class GameModeDialog {
public:
    bool IsParticipant(unsigned int creatureId);
};

class GameMode {
public:
    int pad0[0x5C / 4];
    int modeNumber;      // 0x5C
};

class ModeTable {
public:
    int pad0[0x10 / 4];
    GameModeDialog* dialog4;   // 0x10
};

class GameModeController {
public:
    int pad0[0x58 / 4];
    ModeTable* modes;          // 0x58
    int pad1[(0x74 - 0x5C) / 4];
    GameMode* currentModeObject;  // 0x74
};

class CClientExoApp {
public:
    int pad0[0x114 / 4];
    GameModeController* gameModeController;  // 0x114
};

extern CClientExoApp* g_clientExoApp;

class CCCreature {
public:
    int pad0[1];
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attribute;  // 0x4
    bool IsInConversation();
};

// FUNCTION: 0x006A2960
bool CCCreature::IsInConversation()
{
    bool result = false;
    GameModeController* gmc = g_clientExoApp->gameModeController;
    GameMode* mode = gmc->currentModeObject;
    if (mode != 0 && mode->modeNumber == 4)
    {
        unsigned int id = attribute.Get();
        GameModeDialog* dlg = gmc->modes->dialog4;
        result = dlg->IsParticipant(id);
    }
    return result;
}
