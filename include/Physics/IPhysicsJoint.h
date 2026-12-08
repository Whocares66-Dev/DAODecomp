#pragma once

namespace ECBase
{
class ECString;
}
namespace Physics { class IPhysicsActor; }

namespace Physics
{
class IPhysicsJoint
{
  public:
    virtual ~IPhysicsJoint()
    {
    }
    virtual void GetActors(IPhysicsActor **, IPhysicsActor **) = 0;
    virtual const wchar_t *SetProperty(ECBase::ECString &, const ECBase::ECString &) = 0;
};
} // namespace Physics
