#pragma once

namespace Fesl
{

class AllocatorImpl;

// The FESL allocator's public interface (vftable 0x00AE1770: the destructor, then six pure slots). Init creates
// the AllocatorImpl singleton, which adds Allocate and Free (slots 7 and 8).
class Allocator
{
  public:
    typedef void *(__cdecl *AllocFn)(unsigned size, const char *what, int flags);
    typedef void(__cdecl *FreeFn)(void *p, int flags);
    Allocator()
    {
    }
    static void Init(AllocFn allocFn, FreeFn freeFn); // 0x00426A10
    static AllocatorImpl *GetInstance();              // 0x00422470
    static void Shutdown();                           // 0x004269C0
    virtual ~Allocator()
    {
    } // 0x0041CB70 (scalar deleting; AllocatorImpl's folds into it)
    virtual void SetAllocFunction(void *(__cdecl *allocFn)(unsigned size, const char *what, int flags)) = 0;
    virtual void SetFreeFunction(void(__cdecl *freeFn)(void *p, int flags)) = 0;
    virtual int vf03() = 0;
    virtual int vf04() = 0;
    virtual void vf05(int) = 0;
    virtual void vf06(int) = 0;
};

typedef char Allocator_size[sizeof(Allocator) == 4 ? 1 : -1];

} // namespace Fesl
