#pragma once

namespace Fesl
{

class AchievementManagerParameters;

// The abstract TitleParametersImpl interface at 0x00AE1948 contains the
// fifteen parameter accessors followed by the deleting destructor.
class TitleParameters
{
  public:
    TitleParameters()
    {
    }
    virtual void *GetTitleInfo() = 0;
    virtual const void *GetTitleInfo() const = 0;
    virtual void *GetServerInfo() = 0;
    virtual const void *GetServerInfo() const = 0;
    virtual void *GetFrameworkParameters() = 0;
    virtual const void *GetFrameworkParameters() const = 0;
    virtual AchievementManagerParameters *GetAchievementManagerParameters() = 0;
    virtual const AchievementManagerParameters *GetAchievementManagerParameters() const = 0;
    virtual void *GetAssociationManagerParameters() = 0;
    virtual const void *GetAssociationManagerParameters() const = 0;
    virtual void *GetClubManagerParameters() = 0;
    virtual const void *GetClubManagerParameters() const = 0;
    virtual void *GetGameManagerParameters() = 0;
    virtual const void *GetGameManagerParameters() const = 0;
    virtual void *GetSubobject1D8() = 0;
    virtual ~TitleParameters()
    {
    } // 0x0041CC50
};

} // namespace Fesl
