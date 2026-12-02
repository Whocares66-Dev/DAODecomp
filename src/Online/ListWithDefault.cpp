#include "ListWithDefault.h"

// FUNCTION: 0x0048A880
ListWithDefault::ListWithDefault(ListDefault fallback) : Core::ListQueue<ListDefault>(fallback)
{
}

// FUNCTION: 0x0048A900
ListWithDefault::~ListWithDefault()
{
}

template <> std::list<ListDefault>::iterator std::list<ListDefault>::erase(iterator);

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
