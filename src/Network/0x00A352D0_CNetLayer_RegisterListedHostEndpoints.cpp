#include "CNetLayer.h"
#include "CNetLayerInternal.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"



// FUNCTION: 0x00A352D0
int CNetLayer::RegisterListedHostEndpoints(int listKind)
{
    struct { int result; ECBase::ECString* list; unsigned count; } state;
    state.result = 0;
    struct { unsigned outPort; int outKind; ECBase::ECString name; } parsed;

    unsigned count;
    ECBase::ECString* list;
    if ((char)listKind == 1) {
        if (!(historyHostCount > 0)) goto done;
        {
            ECBase::ECString temp("History");
            parsed.name = temp;
        }
        state.result = 1;
        count = historyHostCount;
        list = (ECBase::ECString *)(historyHosts);
    }
    else if ((char)listKind == 2) {
        if (!(favoriteHostCount > 0)) goto done;
        {
            ECBase::ECString temp("Favorite");
            parsed.name = temp;
        }
        state.result = 1;
        count = favoriteHostCount;
        list = (ECBase::ECString *)(favoriteHosts);
    }
    else {
        if ((char)listKind != 3 || !(buddyHostCount > 0)) goto done;
        {
            ECBase::ECString temp("Buddy");
            parsed.name = temp;
        }
        state.result = 1;
        count = buddyHostCount;
        list = (ECBase::ECString *)(buddyHosts);
    }

    if (joinInProgress == 0) {
        if (count > 0) {
            state.list = list;
            state.count = count;
            while (state.count > 0) {
                unsigned int* outAddress = (unsigned int*)::operator new(0x10);
                void* unused = ::operator new(0x10);
                bool failed = internal->ParseAddressString((char*)state.list->ToNarrow().c_str(), &parsed.outKind, outAddress, unused, &parsed.outPort) == 0;
                if (!failed) {
                    FindOrAddEndpoint(parsed.outKind, outAddress, (int)unused, parsed.outPort);
                    ::operator delete(outAddress);
                    ::operator delete(unused);
                }
                state.list = (ECBase::ECString*)((char*)state.list + 0x1c);
                --state.count;
            }
        }
    }

done:
    return state.result;
}
