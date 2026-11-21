// Candidate for 0x00A33C30 CNetLayer::RecordSessionEntryPing.

#include "CNetLayerSessionListEntry.h"  // verified class header (tools/adopt.py)
#include "INetLayer.h"  // verified class header (tools/adopt.py)




class CNetLayer : public INetLayer {
public:
    virtual int RecordSessionEntryPing(unsigned int index);
private:
    int pad0[(0x43188 - 4) / 4];
    CNetLayerSessionListEntry* sessionEntries;
    __forceinline unsigned int GetReply(unsigned int i, unsigned int k) {
        return k < 4 ? sessionEntries[i].pingReplyTicks[k] : 0xffffffff;
    }
    __forceinline unsigned int GetSend(unsigned int i, unsigned int k) {
        return k < 4 ? sessionEntries[i].pingSendTicks[k] : 0xffffffff;
    }
};

// FUNCTION: 0x00A33C30
int CNetLayer::RecordSessionEntryPing(unsigned int index_00)
{
    int k;
    for (k = 3; k >= 0; k--) {
        if (GetReply(index_00, k) == 0xffffffff)
            goto clear;
    }

    for (k = 3; k >= 0; k--) {
        int d;
        if (GetReply(index_00, k) < GetSend(index_00, k))
            d = 10;
        else
            d = GetReply(index_00, k) - GetSend(index_00, k);
        CNetLayerSessionListEntry* e = &sessionEntries[index_00];
        e->pingTotal += d;
        e->pingCount += 1;
        SetSessionEntryMark(index_00, 1);
    }

clear:
    for (int j = 0; j < 4; j++) {
        if ((unsigned int)j < 4) sessionEntries[index_00].pingSendTicks[j] = 0xffffffff;
        if ((unsigned int)j < 4) sessionEntries[index_00].pingReplyTicks[j] = 0xffffffff;
    }
    sessionEntries[index_00].pingDeadlineTick = 0xffffffff;
    sessionEntries[index_00].pingStarted = 0;
    return 1;
}
