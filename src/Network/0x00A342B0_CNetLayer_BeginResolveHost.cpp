#include <winsock2.h>

#include <CNetLayerInternal.h>
#include <ECBase/ECString.h>
#define DAOH_NOUNION
#define DAOH_HAS_std_wstring
#include <CNetLayer.h>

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
    unsigned int pos = ((ECBase::ECString*)host)->find(L':', 0);
    if (pos != 0xffffffff) {
        internal->BeginResolveHost(((ECBase::ECString*)host)->Left(pos));
    } else {
        internal->BeginResolveHost(*(ECBase::ECString*)host);
    }
    return 1;
}
