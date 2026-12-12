#pragma once

namespace Fesl
{

class AchievementManagerParameters;
class TitleInfo;
class FrameworkParameters;
class AssociationManagerParameters;
class ClubManagerParameters;
class GameManagerParameters;
class ServiceRegistrar;
class ServerInfo;

// The abstract TitleParametersImpl interface at 0x00AE1948 contains the
// fifteen parameter accessors followed by the deleting destructor.
class TitleParameters
{
  public:
    TitleParameters()
    {
    }
    virtual TitleInfo *GetTitleInfo() = 0;
    virtual const TitleInfo *GetTitleInfo() const = 0;
    virtual ServerInfo *GetServerInfo() = 0;
    virtual const ServerInfo *GetServerInfo() const = 0;
    virtual FrameworkParameters *GetFrameworkParameters() = 0;
    virtual const FrameworkParameters *GetFrameworkParameters() const = 0;
    virtual AchievementManagerParameters *GetAchievementManagerParameters() = 0;
    virtual const AchievementManagerParameters *GetAchievementManagerParameters() const = 0;
    virtual AssociationManagerParameters *GetAssociationManagerParameters() = 0;
    virtual const AssociationManagerParameters *GetAssociationManagerParameters() const = 0;
    virtual ClubManagerParameters *GetClubManagerParameters() = 0;
    virtual const ClubManagerParameters *GetClubManagerParameters() const = 0;
    virtual GameManagerParameters *GetGameManagerParameters() = 0;
    virtual const GameManagerParameters *GetGameManagerParameters() const = 0;
    virtual ServiceRegistrar *GetSubobject1D8() = 0;
    virtual ~TitleParameters()
    {
    } // 0x0041CC50
};

} // namespace Fesl
