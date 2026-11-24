// Candidate for 0x00643D00 SaveGame::CharacterSavesFolder.
#include "ECBase/ECString.h"

namespace ECFileAccess {
class Aliases {
public:
    static Aliases* Get();
    const ECBase::ECString* Find(const ECBase::ECString& name);
};
}

class SaveGame {
public:
    static ECBase::ECString __cdecl CharacterSavesFolder(const ECBase::ECString* characterFolder);
};

// FUNCTION: 0x00643D00
ECBase::ECString __cdecl SaveGame::CharacterSavesFolder(const ECBase::ECString* characterFolder)
{
    const ECBase::ECString* folder = characterFolder;
    ECBase::ECString result;
    ECBase::ECString::Format(&result, (unsigned short*)L"%ls%ls\\Saves",
        ECFileAccess::Aliases::Get()->Find(L"PLAYERS")->c_str(), folder->c_str());
    return result;
}
