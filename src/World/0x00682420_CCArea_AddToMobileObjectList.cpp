#include "ECBase/ECDynArray.h"

namespace std { template<> void vector<unsigned int>::push_back(const unsigned int& value); }

#include "CCArea.h"


// FUNCTION: 0x00682420
void CCArea::AddToMobileObjectList(unsigned int objectId)
{
    if (creatures.IndexOf(objectId) == -1) {
        creatures.push_back(objectId);
    }
}
