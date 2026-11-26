#include "CClientExoApp.h"
#include "Gff4/BlockRef.h"

namespace GUI {
class GUICharGenBase {
public:
    bool HandleMessage_ResetMessage(int message);
};
}

namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0x214];
    float unk214;
    float GetEyeColor();
};
}

class SaveGame {
public:
    void GetPlayerCharCharStruct(void* outHandle);
};

extern CClientExoApp* g_clientExoApp;

namespace GUI {

// From src/GUI/0x007FC540_GUI_GUICharGenBase_HandleMessage_ResetMessage.cpp
// FUNCTION: 0x007FC540
bool GUI::GUICharGenBase::HandleMessage_ResetMessage(int message)
{
    g_clientExoApp->NewSaveGame();
    return true;
}

// From src/GUI/0x007FDB40_GUI_GUIPaperdoll_GetEyeColor.cpp
// FUNCTION: 0x007FDB40
float GUI::GUIPaperdoll::GetEyeColor()
{
    return unk214;
}

// From src/GUI/0x007FEF20_GUI_HasSavedPlayerMorph.cpp
// FUNCTION: 0x007FEF20
bool HasSavedPlayerMorph()
{
    int local_18[3];
    int local_c[3];
    g_clientExoApp->saveGame->GetPlayerCharCharStruct(local_18);
    if (local_18[0] == 0) {
        return false;
    }
    reinterpret_cast<Gff4::BlockRef*>(local_18)->GetStructFieldRef(local_c, 0x4236);
    if (local_c[0] == 0) {
        return false;
    }
    unsigned int count = reinterpret_cast<Gff4::BlockRef*>(local_c)->GetListCount();
    return count ? true : false;
}
}
