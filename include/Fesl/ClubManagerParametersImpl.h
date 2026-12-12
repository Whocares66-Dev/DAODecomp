#pragma once

#include "Fesl/ClubManagerParameters.h"

namespace Fesl
{

// TitleParametersImpl+0x204 has this 0x18-byte configuration object (vftable
// 0x00AE226C).
class ClubManagerParametersImpl : public ClubManagerParameters
{
    friend class TitleParametersImpl;

  public:
    ClubManagerParametersImpl();
    virtual void SetClubAttributes(const char **attributes,
                                   unsigned count); // 0x0041ED50
    virtual unsigned GetClubAttributeCount() const  // 0x007B51E0
    {
        return clubAttributes.count;
    }
    virtual const char *const *GetClubAttributes() const // 0x00A222A0
    {
        return clubAttributes.Names();
    }
    virtual void SetClubMemberAttributes(const char **attributes,
                                         unsigned count); // 0x0041EE30
    virtual unsigned GetClubMemberAttributeCount() const; // 0x0041F050
    // Slot 5 folds with SmartData::Attribute::Get at 0x0053CC40.
    virtual const char *const *GetClubMemberAttributes() const
    {
        return clubMemberAttributes.Names();
    }
    virtual ~ClubManagerParametersImpl() throw(); // 0x0041EFD0, deleting entry
                                                  // 0x004240C0
    virtual void SetMaxMyClubCount(int count);    // 0x00423EF0
    virtual int GetMaxMyClubCount() const;        // 0x0041F060

    void Dump() const; // 0x0041EF10

  private:
    struct AttributeList
    {
        // One allocation contains a table of name pointers followed by the 64-byte strings.
        void *storage;
        unsigned count;

        char **Names() const
        {
            return static_cast<char **>(storage);
        }
        void Assign(const char **strings, unsigned size);
    };

    AttributeList clubAttributes;       // +0x04
    AttributeList clubMemberAttributes; // +0x0C
    int maxMyClubCount;
};

} // namespace Fesl
