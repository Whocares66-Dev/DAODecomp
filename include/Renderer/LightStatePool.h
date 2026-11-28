#pragma once
#include <windows.h>
#include <new>
#include "Multithreading/ScopedLock.h"
#include "ECBase/ECDynArray.h"
#include "Renderer/LightState.h"

namespace ECBase
{
template <> ECDynArray<void *>::ECDynArray(unsigned int);
template <> ECDynArray<Renderer::LightState *>::ECDynArray(unsigned int);
} // namespace ECBase

namespace std
{
template <> void vector<Renderer::LightState *>::_Tidy() throw();
template <> void vector<void *>::push_back(void *const &);
template <> void vector<Renderer::LightState *>::resize(size_type);
template <> vector<void *>::size_type vector<void *>::size() const;
} // namespace std

namespace Renderer
{
class LightStatePool
{
  public:
    ECBase::ECDynArray<void *> items;
    ECBase::ECDynArray<LightState *> freeList;
    union {
        unsigned int count;
        unsigned int unk20;
    };
    Multithreading::Mutex mutex;

    LightStatePool(unsigned int count);
    ~LightStatePool();
    void Release(void *item);
    void ReleaseAll();
    bool Grow(unsigned int n);
    void *Acquire();
    LightState *AcquireConstructed();
};
} // namespace Renderer
