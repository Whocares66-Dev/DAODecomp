#pragma once

class ILodRecycler
{
  public:
    virtual inline ~ILodRecycler(); // slot 0, 0x00616F60
    ILodRecycler();
    virtual bool AcquireObject(unsigned int level, unsigned int id) = 0;
    virtual void ReleaseObject(unsigned int level, unsigned int id) = 0;
    static ILodRecycler *s_instance;
};
