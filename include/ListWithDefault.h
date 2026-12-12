#pragma once

#include "Core/ListQueue.h"
#include "ECBase/ECString.h"

struct IniSectionEntry : public ECBase::ECString
{
    IniSectionEntry()
    {
    }
    explicit IniSectionEntry(const BaseString &text) : ECBase::ECString(text)
    {
    }
    using ECBase::ECString::operator=;
};

template <> ECBase::ECList<IniSectionEntry>::~ECList();

// Each section pairs its name with a list of values and its default value.
typedef std::pair<ECBase::ECString, ECBase::ECList<IniSectionEntry> > ListDefault;

template <> __forceinline ECBase::ECList<ListDefault>::~ECList()
{
}

namespace Core
{
// This instantiation copies its fallback at +0xC when the list is empty.
template <> class ListQueue<ListDefault> : public ECBase::ECList<ListDefault>
{
  public:
    using std::list<ListDefault>::front;
    __forceinline ~ListQueue()
    {
    }

    ListDefault PopFront(); // 0x004E2830

  protected:
    __forceinline explicit ListQueue(const ListDefault &value) : ECBase::ECList<ListDefault>(CopyFallback(), value)
    {
    }
};
} // namespace Core

class ListWithDefault : public Core::ListQueue<ListDefault>
{
  public:
    ListWithDefault(ListDefault fallback); // 0x0048A880
    ~ListWithDefault();                    // 0x0048A900
};
