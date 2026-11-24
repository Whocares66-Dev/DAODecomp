#include "ECBase/ECDynArray.h"

namespace std { template<> void vector<unsigned int>::push_back(const unsigned int& value); }

class CCArea {
public:
    int pad0[0x680 / 4];
    ECBase::ECDynArray<unsigned int> mobileObjectIds;
    void AddToMobileObjectList(unsigned int objectId);
};

// FUNCTION: 0x00682420
void CCArea::AddToMobileObjectList(unsigned int objectId)
{
    if (mobileObjectIds.IndexOf(objectId) == -1) {
        mobileObjectIds.push_back(objectId);
    }
}
