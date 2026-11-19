extern int DAT_00b58df4;

struct CNetLayerSessionListEntry {
    int unk0;
    int pad0[(0x60 - 4) / 4];
    int unk60;
    int pad1[(0x8c - 0x64) / 4];
};

#include <CNetLayer.h>

// FUNCTION: 0x00A33D90
void CNetLayer::ClearSessionPageMarks(unsigned int page)
{
    unsigned int i = sessionPageSize * page;
    if (i <= pageMarkLimit[page]) {
        do {
            if (sessionEntries[i].unk0 != DAT_00b58df4)
                sessionEntries[i].unk60 = 0;
            ++i;
        } while (i <= pageMarkLimit[page]);
    }
    sessionPageFlags[page] = 0;
}
