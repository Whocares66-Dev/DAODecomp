// keeps its own CNetLayer: C2065 'windowState0' : undeclared identifier
class CNetLayer {
public:
    int HasUsedConnection();
private:
    int pad0[6];
    int windowState0;
    int pad1[0x950 / 4 - 1];
    int windowState1;
    int pad2[0x950 / 4 - 1];
    int windowState2;
    int pad3[0x950 / 4 - 1];
    int windowState3;
};

// FUNCTION: 0x00A345A0
int CNetLayer::HasUsedConnection()
{
    unsigned int i = 0;
    int* p = &windowState0;
    do {
        if (*p == 1)
            return 1;
        ++i;
        p = (int*)((char*)p + 0x950);
    } while (i < 4);
    return 0;
}
