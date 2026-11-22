#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace std {

}

namespace ECBase {

}

class String {
public:
    ECBase::ECString ToLowerAscii();
};

class ECResMan {
public:
    static bool IsGpuRimName(void* name);
};

// FUNCTION: 0x004CC2F0
bool ECResMan::IsGpuRimName(void* name)
{
    return ((String*)name)->ToLowerAscii().Find(L".gpu.rim", 0) != -1;
}
