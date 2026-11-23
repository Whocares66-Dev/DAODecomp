#include "ECBase/ECString.h"

class CCParty {
public:
    ECBase::ECString* GetFirstNameString();
    ECBase::ECString* GetLastNameString();
    ECBase::ECString GetFullNameString();
};

__declspec(noinline) ECBase::ECString* CCParty::GetFirstNameString() { return 0; }
__declspec(noinline) ECBase::ECString* CCParty::GetLastNameString() { return 0; }

// FUNCTION: 0x0062ECC0
ECBase::ECString CCParty::GetFullNameString()
{
    return (*GetFirstNameString() + L" ") + *GetLastNameString();
}
