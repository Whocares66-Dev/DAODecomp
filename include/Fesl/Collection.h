#pragma once

#include <EASTL/list.h>

namespace Fesl
{

// The read-only collections the achievement manager hands out: a counted, indexed and sortable list of elements.
// Every instantiation's table folds into one (0x00AE1A0C: the deleting destructor and three pure slots).
template <class Element> class Collection
{
  public:
    typedef int(__cdecl *Compare)(const Element *, const Element *);

    Collection()
    {
    }
    virtual ~Collection()
    {
    }
    virtual unsigned Count() const = 0;
    virtual Element *At(int index) = 0;
    virtual void Sort(Compare compare) = 0;
};

// The named kind also finds an element by its name (the element's slot 1).
template <class Element> class NamedCollection
{
  public:
    typedef int(__cdecl *Compare)(const Element *, const Element *);

    NamedCollection()
    {
    }
    virtual ~NamedCollection()
    {
    }
    virtual unsigned Count() const = 0;
    virtual Element *Find(const char *name) = 0;
    virtual Element *At(int index) = 0;
    virtual void Sort(Compare compare) = 0;
};

// The concrete collections keep their elements in an EASTL list; their Count, At and Find are the same code for
// every element type (the exe keeps one body of each: 0x0043FB10, 0x00438D40, 0x00438280).

} // namespace Fesl
