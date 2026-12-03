#pragma once

#include "Core/ListQueue.h"
#include "ECBase/ECString.h"

// Each section pairs its name with a list of values and its default value.
typedef std::pair<ECBase::ECString, ECBase::ECList<ECBase::ECString> > ListDefault;

namespace Core
{
// This instantiation copies its fallback at +0xC when the list is empty.
template <> class ListQueue<ListDefault> : public std::list<ListDefault>
{
  public:
    __forceinline ~ListQueue()
    {
    }

    ListDefault PopFront(); // 0x004E2830

  protected:
    __forceinline explicit ListQueue(const ListDefault &value) : fallback(value)
    {
    }

    ListDefault fallback;
};
} // namespace Core

class ListWithDefault : public Core::ListQueue<ListDefault>
{
  public:
    ListWithDefault(ListDefault fallback); // 0x0048A880
    ~ListWithDefault();                    // 0x0048A900
};

typedef char ListWithDefault_size[sizeof(ListWithDefault) == 0x50 ? 1 : -1];
