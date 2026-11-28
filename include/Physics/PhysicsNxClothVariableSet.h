#pragma once
#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "../../foundation/include/NxMat34.h")
#include <cloth/NxCloth.h>

namespace Physics
{
class IPhysicsVariableSet
{
  public:
    virtual ~IPhysicsVariableSet()
    {
    }
    virtual void Apply() = 0;
    virtual bool vf08()
    {
        return false;
    }
    virtual unsigned int vf0C()
    {
        return 0;
    }
    virtual bool vf10()
    {
        return false;
    }
    virtual NxCloth *vf14()
    {
        return 0;
    }
    virtual bool vf18()
    {
        return false;
    }
    virtual bool vf1C()
    {
        return false;
    }
    virtual bool vf20()
    {
        return false;
    }
    virtual bool vf24()
    {
        return false;
    }
    virtual bool vf28()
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
    virtual bool vf10()
    {
        return true;
    }
    virtual NxCloth *vf14()
    {
        return nxCloth;
    }
    virtual bool vf28()
    {
        return true;
    }
    NxCloth *nxCloth;
    T value;
    int parameter;
};
} // namespace Physics
