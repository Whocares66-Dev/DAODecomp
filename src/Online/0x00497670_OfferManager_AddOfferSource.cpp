#include "ECBase/ECString.h"

namespace ECResMan {
class ResMan {
public:
    char AddSource(const ECBase::ECString& path, bool flag, int priority, int a4, int a5, int a6, int a7);
};
ResMan* __cdecl Manager();
}

class OfferManager {
public:
    static bool __stdcall AddOfferSource(const ECBase::ECString* a, const ECBase::ECString* b, int priority, bool withSubfolders);
};

// FUNCTION: 0x00497670
bool __stdcall OfferManager::AddOfferSource(const ECBase::ECString* a, const ECBase::ECString* b, int priority, bool withSubfolders)
{
    bool result = false;
    if (withSubfolders) {
        bool ok = ECResMan::Manager()->AddSource(ECBase::ECString(L"OFFERS:") + *a + L"\\" + *b, true, priority, 0, 0, 0, 0) != 0;
        if (ok) { result = true; } else {
            ok = ECResMan::Manager()->AddSource(ECBase::ECString(L"BUILD_OFFERS:") + *a + L"\\" + *b, true, priority, 0, 0, 0, 0) != 0;
            if (ok) {
                result = true;
            }
        }
    } else {
        bool ok = ECResMan::Manager()->AddSource(ECBase::ECString(L"OFFERS:") + *a + L"\\" + *b, false, priority, 0, 0, 0, 0) != 0;
        if (ok) { result = true; } else {
            ok = ECResMan::Manager()->AddSource(ECBase::ECString(L"BUILD_OFFERS:") + *a + L"\\" + *b, false, priority, 0, 0, 0, 0) != 0;
            if (ok) {
                result = true;
            }
        }
    }
    return result;
}

