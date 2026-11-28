#pragma once

class CSpeedTreeAllocator
{
  public:
    virtual CSpeedTreeAllocator *DeletingDestructor(unsigned char flags);
    virtual void Allocate() = 0;
    virtual void Free() = 0;
    ~CSpeedTreeAllocator()
    {
    }
};
