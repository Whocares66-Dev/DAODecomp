#include <winsock2.h>

// Isolate the network headers' legacy string declarations from the STL typedefs.
#define std NetHeaderStd
#include <CNetLayerInternal.h>
#define DAOH_NOUNION
#define DAOH_HAS_std_wstring
#include <CNetLayer.h>
#undef std
#include <ECBase/ECString.h>

unsigned int FUN_0041E870();

#pragma inline_depth(0)
// FUNCTION: 0x00A342B0
int CNetLayer::BeginResolveHost(void* host, int seconds)
{
    if (resolvingHost == 1)
        return 0;
    resolvingHost = 1;
    resolveFinished = 0;
    resolveResult = 0;
    resolveDeadlineTick = FUN_0041E870() + seconds * 1000;
    unsigned int pos = ((std::basic_string<unsigned short>*)host)->find(0x3a, 0);
    if (pos != 0xffffffff) {
        internal->BeginResolveHost((const NetHeaderStd::wstring&)((ECBase::ECString*)host)->Left(pos));
    } else {
        internal->BeginResolveHost(*(NetHeaderStd::wstring*)host);
    }
    return 1;
}
