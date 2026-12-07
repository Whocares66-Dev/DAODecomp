#pragma once
#include "Resources.h"

class StringHandlePair
{
  public:
    ~StringHandlePair();
    StringHandlePair(const ECBase::ECString &name, const Resources *handle);
    StringHandlePair(const StringHandlePair &source);
    ECBase::ECString text;
    // Release is explicit in the owning pair; this storage has no destructor.
    struct ResourceStorage
    {
        Resource *resource;
        static __forceinline void Construct(const Resources &other, void *storage)
        {
            reinterpret_cast<Resources *>(storage)->Resources::Resources(other);
        }
        __forceinline ResourceStorage(const Resources &other)
        {
            Construct(other, this);
        }
        __forceinline ResourceStorage(const ResourceStorage &other)
        {
            Construct(reinterpret_cast<const Resources &>(other), this);
        }
        __forceinline void Release()
        {
            reinterpret_cast<Resources *>(this)->Release();
        }
        operator Resources &()
        {
            return *reinterpret_cast<Resources *>(this);
        }
        operator const Resources &() const
        {
            return *reinterpret_cast<const Resources *>(this);
        }
    } res;
};
