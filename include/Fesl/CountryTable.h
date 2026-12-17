#pragma once

#include "Fesl/FeslAlloc.h"
#include "Fesl/CountryTableInterface.h"
#include <EASTL/vector.h>

namespace Fesl
{
struct CountryRecord;

// The entry store behind the country list (its +4 base). The vector and each entry come from the FESL allocator.
class CountryStore
{
  public:
    typedef eastl::vector<CountryTableInterface::Entry *> Entries;

    CountryStore() : entries(0)
    {
    }
    ~CountryStore();
    void Clear(); // 0x00433800: frees every entry and the vector
    // 0x00435990: frees the entries, creates the vector when missing and reserves count.
    void Reserve(int count);

    void Append(const CountryRecord *source); // 0x004359F0

    Entries *entries;
};

// The session's country list (8 bytes, vftable 0x00AE5394); 0x00435070 creates one at session +0x00.
class CountryTable : public CountryTableInterface, public CountryStore
{
  public:
    CountryTable();
    virtual unsigned GetCount();                                       // 0x00433E40 (folded with 0x00AE5494's)
    virtual Entry *GetAt(unsigned index);                              // 0x00433A80
    virtual bool vf08(const char *code, int day, int month, int year); // 0x00431BC0: old enough by minimumAge
    virtual bool vf0C(const char *code, int day, int month, int year); // 0x00431C20: old enough by minimumAge2
    virtual void vf10(const char *code, int position);                 // 0x00435C60: moves the entry to position
    // The implicit destructor: scalar deleting 0x00433E80.

    Entry *FindByCode(const char *code); // 0x00431B50

    static void *operator new(size_t size)
    {
        return FUN_0041E210(size);
    }

    static void operator delete(void *p, unsigned int size)
    {
        FESL::Free(p, size);
    }
};

} // namespace Fesl
