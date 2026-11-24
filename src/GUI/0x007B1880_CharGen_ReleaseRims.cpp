#include "ECBase/ECString.h"
// Candidate for 0x007B1880 CharGen::ReleaseRims.



namespace ECResMan {
struct ResMan {
    bool ReleaseRim( const ECBase::ECString& name);
};
ResMan* Manager();
}

class CharGen {
public:
    static wchar_t* s_rimNames[2];
    static unsigned s_rimCount;
    static void ReleaseRims();
};

// FUNCTION: 0x007B1880
void CharGen::ReleaseRims()
{
    for (unsigned i = 0; i < s_rimCount; ++i) {
        ECResMan::Manager()->ReleaseRim(s_rimNames[i]);
    }
}
