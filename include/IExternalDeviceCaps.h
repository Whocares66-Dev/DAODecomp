#pragma once

class IExternalDeviceCaps
{
  public:
    virtual ~IExternalDeviceCaps() = 0;
    virtual int GetTechnique() = 0;
    virtual void *vf08() = 0;
    virtual int *GetValuePointer() = 0;
};
