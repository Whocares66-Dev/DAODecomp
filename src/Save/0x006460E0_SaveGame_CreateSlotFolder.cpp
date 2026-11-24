#include "ECBase/ECString.h"

namespace ECFileAccess {
bool __cdecl CreateDirectory(const ECBase::ECString& path, bool recursive);
}

class SaveGame {
public:
    bool CreateSlotFolder(int slot, int kind);
    static ECBase::ECString __stdcall MakeNewHeroFolderName();
    static ECBase::ECString __cdecl SlotFolder(ECBase::ECString* name, int slot, int kind);
    char pad0[0x18];
    ECBase::ECString characterFolderName;
};

// FUNCTION: 0x006460E0
bool SaveGame::CreateSlotFolder(int slot, int kind)
{
    if (characterFolderName.empty()) {
        characterFolderName = MakeNewHeroFolderName();
    }
    ECBase::ECString folder = SlotFolder(&characterFolderName, slot, kind);
    if (!ECFileAccess::CreateDirectory(folder, true)) {
        return false;
    }
    return true;
}
