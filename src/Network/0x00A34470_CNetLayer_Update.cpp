#include "INetLayer.h"  // verified class header (tools/adopt.py)
class CNetLayerInternal;

unsigned int FUN_0041E870();



class CNetLayerWindow {
public:
    int unk0;
    int unk4;
    int state8;
    char pad[0x950 - 0xC];
    int HasQueuedOutgoing();
    int Service(unsigned int code);
};

#define DAOH_HAS_CNetLayerWindow
#include <CNetLayer.h>

// FUNCTION: 0x00A34470
int CNetLayer::Update(unsigned int mask)
{
    int one = 1;
    if (mask == 0x400000) {
        if (sessionListingActive == one) {
            KeepHostEndpointAlive();
            if (FUN_0041E870() - lastListingPollTick >= 10000) {
                lastListingPollTick = FUN_0041E870();
                if (historyHostCount > 0 && historyHosts != 0)
                    RegisterListedHostEndpoints(1);
                if (favoriteHostCount > 0 && favoriteHosts != 0)
                    RegisterListedHostEndpoints(2);
                if (buddyHostCount > 0 && buddyHosts != 0)
                    RegisterListedHostEndpoints(3);
            }
        }
        if (joinInProgress == one) {
            if (PollJoin() == 0)
                CancelJoin();
        }
    } else if (mask == 0x800000) {
        if (FUN_0041E870() - lastEndpointPurgeTick >= 30000) {
            lastEndpointPurgeTick = FUN_0041E870();
            PurgeStaleEndpoints();
        }
    }
    anyWindowHasQueuedOutgoing = 0;
    unsigned int i = 0;
    CNetLayerWindow* w = windows;
    do {
        if (w->state8 == one) {
            if (w->HasQueuedOutgoing() == one)
                anyWindowHasQueuedOutgoing = one;
            w->Service(mask);
        }
        i = i + one;
        w = (CNetLayerWindow*)((char*)w + 0x950);
    } while (i <= highestWindowIndex);
    return 1;
}
