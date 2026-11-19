class CNetLayerPlayerInfo {
public:
    void Clear();
private:
    int pad[0x100 / 4];
};

class CNetLayerWindow {
public:
    void ReleaseAllFrames();
private:
    int pad[0x950 / 4];
};

class CNetLayer {
public:
    int RemovePlayer(int playerId, int a2, int a3, int a4);
    __declspec(noinline) int FindActiveConnection(int id, int* outIndex);
private:
    int pad0[4];
    CNetLayerWindow windows[4];
    CNetLayerPlayerInfo players[4];
    int pad1[(0x43114 - 0x2950) / 4];
    int sessionOpen;
};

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
