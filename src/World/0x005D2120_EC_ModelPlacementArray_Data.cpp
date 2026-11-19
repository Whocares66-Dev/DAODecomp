// Candidate for 0x005D2120 EC::ModelPlacementArray::Data. Check: python tools/daocheck.py <this file>

namespace EC {
class ModelPlacementArray {
public:
    void* Data();
    void* base;
    int count;
};
}

// FUNCTION: 0x005D2120
void* EC::ModelPlacementArray::Data()
{
    if (count == 0) {
        return 0;
    }
    return base;
}
