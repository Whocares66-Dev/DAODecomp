#include "ECBase/ECDynArray.h"

namespace std { template<> void vector<unsigned int>::push_back(const unsigned int& value); }

#include "CCArea.h"


// FUNCTION: 0x006823F0
void CCArea::AddToStaticObjectList(unsigned int id)
{
    ECBase::ECDynArray<unsigned int>* ids = &staticObjectIds;
    if (ids->IndexOf(id) == -1)
    {
        ids->push_back(id);
    }
}
