#pragma once

#include "Fesl/FeslAlloc.h"
#include "Fesl/FeslUnknown_00431160.h"
#include <EASTL/vector.h>

namespace Fesl
{

// The entry store behind the country list (its +4 base). The vector and each entry come from the FESL allocator.
class FeslUnknown_00433800
{
  public:
    typedef eastl::vector<FeslUnknown_00431160::Entry *> Entries;

    __forceinline FeslUnknown_00433800() : entries(0)
    {
    }
    __forceinline ~FeslUnknown_00433800()
    {
        FUN_00433800();
    }
    void FUN_00433800(); // 0x00433800: frees every entry and the vector
    // 0x00435990: frees the entries, creates the vector when missing and reserves count.
    void FUN_00435990(int count);

    Entries *entries;
};

// The session's country list (8 bytes, vftable 0x00AE5394); 0x00435070 creates one at session +0x00.
class FeslUnknown_00431B50 : public FeslUnknown_00431160, public FeslUnknown_00433800
{
  public:
    virtual unsigned GetCount();                                       // 0x00433E40 (folded with 0x00AE5494's)
    virtual Entry *GetAt(unsigned index);                              // 0x00433A80
    virtual bool vf08(const char *code, int day, int month, int year); // 0x00431BC0: old enough by minimumAge
    virtual bool vf0C(const char *code, int day, int month, int year); // 0x00431C20: old enough by minimumAge2
    virtual void vf10(const char *code, int position);                 // 0x00435C60: moves the entry to position
    // The implicit destructor: scalar deleting 0x00433E80.

    Entry *FindByCode(const char *code); // 0x00431B50

    static void operator delete(void *p, unsigned int size)
    {
        FESL::Free(p, size);
    }
};

typedef char FeslUnknown_00431B50_size[sizeof(FeslUnknown_00431B50) == 8 ? 1 : -1];

} // namespace Fesl
