#pragma once

namespace Fesl
{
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
} // namespace Fesl
