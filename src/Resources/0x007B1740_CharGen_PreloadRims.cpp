#include "ECBase/ECString.h"


namespace ECResMan {
struct ResMan {
    void LoadRim( const ECBase::ECString& name, bool async, int a, int b, int offsetOverride, int c, int d);
};
ResMan* Manager();
}

class CharGen {
public:
    static wchar_t* s_rimNames[2];
    static unsigned s_rimCount;
    static void PreloadRims();
};

// FUNCTION: 0x007B1740
void CharGen::PreloadRims()
{
    for (unsigned i = 0; i < s_rimCount; ++i) {
        ECResMan::Manager()->LoadRim(s_rimNames[i], false, 0, 0, -1, -1, -1);
    }
}
