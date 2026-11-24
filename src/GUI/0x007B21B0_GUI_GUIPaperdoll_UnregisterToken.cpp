#include "ECBase/ECString.h"
// Candidate for 0x007B21B0 GUI::GUIPaperdoll::UnregisterToken.


namespace SmartData {
class TokenData {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual unsigned int GetTokenHash(const ECBase::ECString& name);
};

class TokenManager {
public:
    int pad0;
    TokenData data;   // +0x4
    static TokenManager* Get();
    void ClearObject(unsigned int hash);
};
}

namespace GUI {
}
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// The token object of that name is cleared: the name is the caller's temporary.
static __forceinline void ClearToken(const ECBase::ECString& name)
{
    SmartData::TokenManager* tm = SmartData::TokenManager::Get();
    tm->ClearObject(tm->data.GetTokenHash(name));
}

// FUNCTION: 0x007B21B0
void GUI::GUIPaperdoll::UnregisterToken()
{
    ClearToken(L"Paperdoll");
}
