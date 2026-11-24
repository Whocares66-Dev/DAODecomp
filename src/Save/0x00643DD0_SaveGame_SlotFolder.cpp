#include "ECBase/ECString.h"

namespace ECFileAccess {
class Aliases {
public:
    static Aliases* Get();
    ECBase::ECString* Find(const ECBase::ECString& name);
};
}

class SaveGame {
public:
    static ECBase::ECString __cdecl SlotPrefix(int kind);
    static ECBase::ECString __cdecl SlotFolder(const ECBase::ECString& character, int slot, int kind);
};

// FUNCTION: 0x00643DD0
ECBase::ECString __cdecl SaveGame::SlotFolder(const ECBase::ECString& character, int slot, int kind)
{
    ECBase::ECString result;
    ECBase::ECString::Format(&result, (unsigned short*)L"%ls%ls\\Saves\\%ls%d",
        ECFileAccess::Aliases::Get()->Find(L"PLAYERS")->c_str(), character.c_str(), SlotPrefix(kind).c_str(), slot);
    return result;
}
