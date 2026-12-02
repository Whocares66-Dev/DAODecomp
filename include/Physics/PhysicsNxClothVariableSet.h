#pragma once
#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "../../foundation/include/NxMat34.h")
#include <cloth/NxCloth.h>

class NxActor;

namespace Physics
{
class IPhysicsVariableSet
{
  public:
    virtual ~IPhysicsVariableSet()
    {
    }
    virtual void Apply() = 0;
    virtual bool IsActorVariableSet()
    {
        return false;
    }
    virtual NxActor *GetNxActor()
    {
        return 0;
    }
    virtual bool IsClothVariableSet()
    {
        return false;
    }
    virtual NxCloth *GetNxCloth()
    {
        return 0;
    }
    virtual bool IsActorPositionSet()
    {
        return false;
    }
    virtual bool IsActorOrientationSet()
    {
        return false;
    }
    virtual bool IsActorPoseSet()
    {
        return false;
    }
    virtual bool vf24()
    {
        return false;
    }
    virtual bool IsClothFloatSet()
    {
        return false;
    }
};
template <class T> class PhysicsNxClothVariableSet : public IPhysicsVariableSet
{
  public:
    PhysicsNxClothVariableSet()
    {
        nxCloth = 0;
    }
    virtual ~PhysicsNxClothVariableSet()
    {
    }
    virtual void Apply();
    virtual bool IsClothVariableSet()
    {
        return true;
    }
    virtual NxCloth *GetNxCloth()
    {
        return nxCloth;
    }
    virtual bool IsClothFloatSet()
    {
        return true;
    }
    NxCloth *nxCloth;
    T value;
    int parameter;
};
} // namespace Physics
