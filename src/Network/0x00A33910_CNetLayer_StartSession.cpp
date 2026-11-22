#include "ECBase/ECString.h"

// The game calls the wide-string copy assignment out of line.
struct SessionNameAssignment {
    std::wstring& FUN_004C2AB0(const std::wstring& other);
};

// keeps its own CNetLayer: C2039 'Assign' : is not a member of 'std::wstring'
class CNetLayer {
public:
    int StartSession(void* name, unsigned int maxPlayers);
private:
    char pad0[0x43114];
    int sessionOpen;
    std::wstring sessionName;
    ECBase::ECString playerPassword;
    ECBase::ECString gameMasterPassword;
    unsigned int maxPlayers;
};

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
