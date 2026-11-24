#include "ECBase/ECString.h"

namespace ECFileAccess {
bool __cdecl CreateDirectory(const ECBase::ECString& path, bool recursive);
class Aliases {
public:
    static unsigned int Get();
    const ECBase::ECString* Find(const ECBase::ECString& name);
};
}

class SaveGame {
public:
    bool CreateCharacterFolder();
    static ECBase::ECString __stdcall MakeNewHeroFolderName();
    char pad0[0x18];
    ECBase::ECString characterFolderName;
};

// FUNCTION: 0x00645FC0
bool SaveGame::CreateCharacterFolder()
{
    if (characterFolderName.empty()) {
        characterFolderName = MakeNewHeroFolderName();
    }
    ECBase::ECString folder(((ECFileAccess::Aliases*)ECFileAccess::Aliases::Get())->Find(L"PLAYERS")->c_str());
    folder.append(characterFolderName.c_str());
    if (!ECFileAccess::CreateDirectory(folder, true)) {
        return false;
    }
    return true;
}
