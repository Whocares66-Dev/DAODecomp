#pragma once

namespace Fesl
{

// Abstract club parameter interface at vftable 0x00AE18A4.
class ClubManagerParameters
{
  public:
    ClubManagerParameters()
    {
    }
    virtual void SetClubAttributes(const char **attributes, unsigned count) = 0;
    virtual unsigned GetClubAttributeCount() const = 0;
    virtual const char *const *GetClubAttributes() const = 0;
    virtual void SetClubMemberAttributes(const char **attributes, unsigned count) = 0;
    virtual unsigned GetClubMemberAttributeCount() const = 0;
    virtual const char *const *GetClubMemberAttributes() const = 0;
    virtual ~ClubManagerParameters() throw()
    {
    }
};

typedef char FeslUnknown_0041CC10_size[sizeof(ClubManagerParameters) == 4 ? 1 : -1];

} // namespace Fesl
