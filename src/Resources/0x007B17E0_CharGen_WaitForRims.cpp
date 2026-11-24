#include "ECBase/ECString.h"


namespace ECResMan {
struct ResMan {
    int GetRimLoadState( const ECBase::ECString& name);
};
ResMan* Manager();
}

class CharGen {
public:
    static wchar_t* s_rimNames[2];
    static unsigned s_rimCount;
    static void WaitForRims();
};

// FUNCTION: 0x007B17E0
void CharGen::WaitForRims()
{
    for (unsigned i = 0; i < s_rimCount; ++i) {
        int state;
        do {
            state = ECResMan::Manager()->GetRimLoadState(s_rimNames[i]);
        } while (state == 1);
    }
}
