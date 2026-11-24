#include "ECBase/ECDynArray.h"

namespace std { template<> void vector<unsigned int>::push_back(const unsigned int& value); }

class CCArea {
public:
    char pad0[0x670];
    ECBase::ECDynArray<unsigned int> staticObjectIds;
    void AddToStaticObjectList(unsigned int id);
};

// FUNCTION: 0x006823F0
void CCArea::AddToStaticObjectList(unsigned int id)
{
    ECBase::ECDynArray<unsigned int>* ids = &staticObjectIds;
    if (ids->IndexOf(id) == -1)
    {
        ids->push_back(id);
    }
}
