#pragma once
#include <EASTL/list.h>

namespace Fesl
{
class FeslUnknown_00437050;

// The concrete lists share Count, Find and At. Their sort comparators
// operate on the element interface at node + 8.
template <class Element> class FeslUnknown_00438280
{
  public:
    typedef int(__cdecl *Compare)(const Element *, const Element *);
    virtual ~FeslUnknown_00438280()
    {
    }
    virtual unsigned Count() const = 0;
    virtual Element *Find(const char *) = 0;
    virtual Element *At(int index) = 0;
    virtual void Sort(Compare compare) = 0;
};

// 0x00440070 constructs the list at manager +0x60, with table 0x00AE5760.
class FeslUnknown_00440040 : public FeslUnknown_00438280<FeslUnknown_00437050>
{
  public:
    virtual ~FeslUnknown_00440040();
    virtual unsigned Count() const;                   // 0x0043FB10
    virtual FeslUnknown_00437050 *Find(const char *); // 0x00438280
    virtual FeslUnknown_00437050 *At(int index);      // 0x00438D40
    virtual void Sort(Compare compare);               // 0x0043FAD0
    eastl::list<FeslUnknown_00437050> groups;
};
typedef char GroupListSize[sizeof(FeslUnknown_00440040) == 0x10 ? 1 : -1];
} // namespace Fesl
