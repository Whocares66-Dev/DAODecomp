#pragma once

namespace Fesl
{

// The abstract country list the session keeps at +0x00 (vftable 0x00AE4B64: five pure slots, then the scalar
// deleting destructor 0x00431160, which frees with the global operator delete).
class CountryTableInterface
{
  public:
    CountryTableInterface()
    {
    }
    // One 0x90-byte entry (0x00435C60 copies one with rep movsd 0x24): a display name, the code the lookups
    // compare, and two age limits in years.
    struct Entry
    {
        char name[0x80];
        char code[4];     // +0x80
        int minimumAge;   // +0x84, checked by 0x00431BC0
        int minimumAge2;  // +0x88, checked by 0x00431C20
        int defaultOptIn; // +0x8C
    };

    virtual unsigned GetCount() = 0;
    virtual Entry *GetAt(unsigned index) = 0;
    virtual bool vf08(const char *code, int day, int month, int year) = 0;
    virtual bool vf0C(const char *code, int day, int month, int year) = 0;
    virtual void vf10(const char *code, int position) = 0;
    virtual __forceinline ~CountryTableInterface()
    {
    } // 0x00431160 (scalar deleting)
};

typedef char FeslUnknown_00431160_Entry_size[sizeof(CountryTableInterface::Entry) == 0x90 ? 1 : -1];

} // namespace Fesl
