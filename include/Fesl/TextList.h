#pragma once

#include "Fesl/FeslAlloc.h"
#include <EASTL/string.h>
#include <EASTL/vector.h>

namespace Fesl
{

// The abstract string list: two pure slots, then the inline destructor. Its table folds with
// TxnService's 0x00AE4B7C, which the list's scalar deleting destructor restores.
class TextListInterface
{
  public:
    TextListInterface()
    {
    }
    virtual unsigned GetCount() = 0;
    virtual const char *GetAt(unsigned index) = 0;
    virtual ~TextListInterface()
    {
    }
};

// The string store behind the list (its +4 base): 0x00433890 frees every string and the vector; 0x00436160
// and 0x004361C0 are called with the store's address (list + 4).
class TextStore
{
  public:
    typedef eastl::vector<eastl::string *> Strings;

    TextStore() : strings(0)
    {
    }
    ~TextStore();
    void Clear();                             // 0x00433890
    void Reserve(int count);                  // 0x00436160: clears, creates the vector when missing and reserves count
    void Append(const eastl::string *source); // 0x004361C0

    Strings *strings; // +0x04 of the list
};

// The session's 8-byte string lists at +0x04 and +0x08 (vftable 0x00AE5494, created by 0x00435070). The scalar
// deleting destructor 0x00435150 frees the strings (0x00433890) and restores the interface table 0x00AE4B7C.
class TextList : public TextListInterface, public TextStore
{
  public:
    TextList();
    virtual unsigned GetCount();               // 0x00433E40 (folded with CountryTable::GetCount)
    virtual const char *GetAt(unsigned index); // 0x00433E60
    // The implicit destructor: scalar deleting 0x00435150.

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
