#pragma once

class CSpeedTreeAllocator
{
  public:
    virtual CSpeedTreeAllocator *DeletingDestructor(unsigned char flags);
    virtual void *Allocate(unsigned int size, const char *tag) = 0;
    virtual void Free(void *memory) = 0;
    ~CSpeedTreeAllocator()
    {
    }
};
