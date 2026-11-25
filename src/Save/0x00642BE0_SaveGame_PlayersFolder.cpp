#include "ECBase/ECString.h"


namespace ECFileAccess {
class Aliases {
public:
    static Aliases* Get();
    ECBase::ECString* Find(const ECBase::ECString& name);
};
}

#include "SaveGame.h"


// FUNCTION: 0x00642BE0
ECBase::ECString __cdecl SaveGame::PlayersFolder()
{
    return ECBase::ECString(*ECFileAccess::Aliases::Get()->Find(L"PLAYERS"));
}
