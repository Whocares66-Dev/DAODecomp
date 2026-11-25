#include "ECBase/ECString.h"

// The game calls the wide-string copy assignment out of line.
struct SessionNameAssignment {
    std::wstring& FUN_004C2AB0(const std::wstring& other);
};

// keeps its own CNetLayer: C2039 'Assign' : is not a member of 'std::wstring'
#include "CNetLayer.h"


// FUNCTION: 0x00A33910
int CNetLayer::StartSession(void* name, unsigned int maxPlayers)
{
    if (sessionOpen == 1)
        return 0;
    sessionOpen = 1;
    reinterpret_cast<SessionNameAssignment&>(sessionName).FUN_004C2AB0(
        *static_cast<const std::wstring*>(name));
    playerPassword.Assign(L"");
    gameMasterPassword.Assign(L"");
    this->maxPlayers = maxPlayers;
    if (maxPlayers > 4)
        this->maxPlayers = 4;
    return 1;
}
