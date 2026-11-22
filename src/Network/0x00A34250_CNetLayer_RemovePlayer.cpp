#include "CNetLayerPlayerInfo.h"  // verified class header (tools/adopt.py)

class CNetLayerWindow {
public:
    void ReleaseAllFrames();
private:
    int pad[0x950 / 4];
};

#define DAOH_NOUNION
#define DAOH_HAS_CNetLayerPlayerInfo
#define DAOH_HAS_CNetLayerWindow
#include <CNetLayer.h>

__declspec(noinline) int CNetLayer::FindActiveConnection(int id, int* outIndex)
{
    unsigned int i = 0;
    int* p = (int*)((char*)this + 0x18 + 4);
    do {
        if (p[-1] == 1 && *p == id) {
            *outIndex = i;
            return 1;
        }
        i++;
        p = (int*)((char*)p + 0x950);
    } while (i < 4);
    return 0;
}

// FUNCTION: 0x00A34250
int CNetLayer::RemovePlayer(int playerId, int a2, int a3, int a4)
{
    if (sessionOpen == 0)
        return 0;
    int id = playerId;
    players[id].Clear();
    if (FindActiveConnection(id, &playerId) == 1)
    {
        windows[playerId].ReleaseAllFrames();
    }
    return 1;
}
