class CNetLayerConn {
public:
    int state;
    int pad0;
    int endpointId;
    int pad1[(0x950 - 12) / 4];
};

// keeps its own CNetLayer: C2065 'conns' : undeclared identifier
class CNetLayer {
public:
    int FindConnectionByEndpoint(int endpointId, int* outIndex);
private:
    int pad0[6];
    CNetLayerConn conns[4];
};

// FUNCTION: 0x00A33730
int CNetLayer::FindConnectionByEndpoint(int endpointId, int* outIndex)
{
    unsigned int i = 0;
    while (!(conns[i].state == 1 && conns[i].endpointId == endpointId)) {
        i = i + 1;
        if (i >= 4) {
            return 0;
        }
    }
    *outIndex = (int)i;
    return 1;
}
