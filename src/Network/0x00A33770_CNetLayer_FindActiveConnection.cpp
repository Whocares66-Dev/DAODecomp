// keeps its own CNetLayer: C2065 'slots' : undeclared identifier
class CNetLayer {
public:
    struct Slot {
        int state;
        int id;
        char pad[0x950 - 8];
    };
    int pad0[6];
    Slot slots[4];

    int FindActiveConnection(int id, int* outIndex);
};

// FUNCTION: 0x00A33770
int CNetLayer::FindActiveConnection(int id, int* outIndex)
{
    unsigned int i = 0;
    int* p = &slots[0].id;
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
