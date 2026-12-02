#include "ECResMan/NameList.h"
#include "ECBase/ECString.h"

template <> std::list<ECBase::ECString>::iterator std::list<ECBase::ECString>::erase(iterator);

// FUNCTION: 0x00616E50
ECBase::ECString Core::ListQueue<ECBase::ECString>::PopFront()
{
    if (!empty())
    {
        ECBase::ECString value = front();
        erase(begin());
        return value;
    }
    return unkC;
}
