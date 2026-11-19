#include <windows.h>

namespace std {
class wstring {
public:
    int pad[7];
    unsigned int find(wchar_t c, unsigned int off) const;
    ~wstring();
};
}

namespace ECBase {
class ECString {
public:
    std::wstring Left(unsigned int count);
};
}

unsigned int FUN_0041E870();

class CNetLayerInternal {
public:
    void BeginResolveHost(const std::wstring& host);
};

#define DAOH_NOUNION
#define DAOH_HAS_std_wstring
#include <CNetLayer.h>

// FUNCTION: 0x00A342B0
int CNetLayer::BeginResolveHost(void* host, int seconds)
{
    if (resolvingHost == 1)
        return 0;
    resolvingHost = 1;
    resolveFinished = 0;
    resolveResult = 0;
    resolveDeadlineTick = FUN_0041E870() + seconds * 1000;
    unsigned int pos = ((std::wstring*)host)->find(0x3a, 0);
    if (pos != 0xffffffff) {
        internal->BeginResolveHost(((ECBase::ECString*)host)->Left(pos));
    } else {
        internal->BeginResolveHost(*(std::wstring*)host);
    }
    return 1;
}
