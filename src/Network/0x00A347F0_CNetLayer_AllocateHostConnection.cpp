// Candidate for 0x00A347F0 CNetLayer::AllocateHostConnection. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

// keeps its own CNetLayer: C3861 'AllocateConnection': identifier not found
class CNetLayer {
public:
    int AllocateConnection(int idA, int idB, int* outIndex);
    int AllocateHostConnection();
private:
    int pad0[0x10C81];
    int hostWindowIndex;
};

// FUNCTION: 0x00A347F0
int CNetLayer::AllocateHostConnection()
{
    return AllocateConnection(1, 2, &hostWindowIndex);
}
