// Candidate for 0x004B07B0 ContentManager::ClearPurchaseList. Check: python tools/daocheck.py <this file>

namespace Core {
class Vector {
public:
    void VectorClear(int flags);
};
}

class ContentManager {
public:
    int pad0[0x1f0 / 4];
    Core::Vector purchaseList;
    bool ClearPurchaseList();
};

// FUNCTION: 0x004B07B0
bool ContentManager::ClearPurchaseList()
{
    purchaseList.VectorClear(0);
    return true;
}
