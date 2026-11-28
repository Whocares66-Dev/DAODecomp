#pragma once
#include "../TwoDimArrayCache.h"

class TwoDimArrayCache::Entry
{
  public:
    Entry()
    {
        Reset();
    }
    virtual ~Entry()
    {
    }
    virtual void Load() = 0;
    union {
        unsigned int key;
        int pad4;
    };
    union {
        unsigned int referenceCount;
        unsigned int refCount;
    };
    void Reset();
    __forceinline unsigned int GetReferenceCount() const
    {
        return referenceCount;
    }
    void Destroy(int flags)
    {
        delete this;
    }
};
