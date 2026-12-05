#include "PCH/OnlinePCH.h"
#include "ListWithDefault.h"

// FUNCTION: 0x004E2830
ListDefault Core::ListQueue<ListDefault>::PopFront()
{
    if (!empty())
    {
        ListDefault value = front();
        erase(begin());
        return value;
    }
    return fallback;
}
