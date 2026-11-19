class CNetLayerPlayerInfo {
public:
    int inUse;
    int pad0[8];
    int windowIndex;
    int pad1[(0x100 - 0x28) / 4];
};

class CNetLayer {
public:
    int GetPlayerEndpointId(int playerIndex, int* outEndpointId);
private:
    int pad0[0x2550 / 4];
    CNetLayerPlayerInfo players[4];
};

// FUNCTION: 0x00A337B0
int CNetLayer::GetPlayerEndpointId(int playerIndex, int* outEndpointId)
{
    if (players[playerIndex].inUse != 0) {
        unsigned int w = players[playerIndex].windowIndex;
        if (*(int*)((char*)this + w * 0x950 + 0x18) != 0) {
            *outEndpointId = *(int*)((char*)this + w * 0x950 + 0x20);
            return 1;
        }
    }
    return 0;
}
