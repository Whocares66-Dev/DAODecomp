#include "ECBase/ECString.h"
// Candidate for 0x00477F10 OnlineFeatures::SetCurrentAccountName. Check: python tools/daocheck.py <this file>



class OnlineFeatures {
public:
    void SetCurrentAccountName(const ECBase::ECString& name);
private:
    int pad0[0x1AFA];           // 0x00..0x6BE8
    ECBase::ECString accountName;   // 0x6BE8
    ECBase::ECString accountName2;  // 0x6C04
};

// FUNCTION: 0x00477F10
void OnlineFeatures::SetCurrentAccountName(const ECBase::ECString& name)
{
    accountName = name;
    if (*(int*)((char*)&name + 0x14) != 0) {
        accountName2 = name;
    }
}
