#include "ECBase/ECString.h"

class ECResMan {
public:
    static ECBase::ECString GetFileExtension(ECBase::ECString* path);
};

extern ECBase::ECString g_emptyString;

// FUNCTION: 0x004E6EE0
ECBase::ECString ECResMan::GetFileExtension(ECBase::ECString* path)
{
    int idx = path->rfind(L'.');
    if (idx != -1) {
        return path->CheckedSubstring(idx + 1, -1);
    }
    return g_emptyString;
}
