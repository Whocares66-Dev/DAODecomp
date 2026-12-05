#include "PCH/WorldPCH.h"
#include "ECResMan/NameList.h"
#include "ECBase/ECString.h"

// FUNCTION: 0x00616E50
ECBase::ECString Core::ListQueue<ECBase::ECString>::PopFront()
{
    if (!empty())
    {
        ECBase::ECString value = front();
        erase(begin());
        return value;
    }
    return defaultValue;
}
