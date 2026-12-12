#pragma once
// Fesl::AllocatorImpl: the FESL library's allocator singleton (pointer at
// 0x00C1D9E0; GetInstance 0x00422470, Init 0x00426A10, Shutdown 0x004269C0). No
// RTTI in the exe, so everything below is read from the instructions.
//
// Init allocates 0xC bytes through the caller's callback at 0x00426A2B or
// calls malloc at 0x00426A4D. Both paths store the vftable 0x00AE2DD4 at +0,
// the allocation callback at +4 and the free callback at +8.
// The nine slots extend Allocator's seven-slot table at 0x00AE1770. Both
// tables share the scalar deleting destructor at 0x0041CB70.

#include "Fesl/Allocator.h"

namespace Fesl
{

class AllocatorImpl : public Allocator
{
    friend class Allocator; // Init sets the callbacks

  public:
    __forceinline AllocatorImpl()
    {
    }
    __forceinline AllocatorImpl(AllocFn alloc, FreeFn freeFn) : pAllocFn(alloc), pFreeFn(freeFn)
    {
    }
    virtual ~AllocatorImpl()
    {
    }
    virtual void SetAllocFunction(void *(__cdecl *allocFn)(unsigned size, const char *what,
                                                           int flags));      // stores +4, ret 4
    virtual void SetFreeFunction(void(__cdecl *freeFn)(void *p, int flags)); // stores +8, ret 4
    virtual int vf03();                                                      // Stub::ReturnZero
    virtual int vf04();                                                      // Stub::ReturnZero
    virtual void vf05(int);                                                  // Stub::NoOp_4
    virtual void vf06(int);                                                  // Stub::NoOp_4
    // slot 7, 0x0041CD80 (ret 8): returns 0 when +4 is null, else calls it as
    // (size, string at 0x00ADFF52, flags).
    virtual void *vf07_Allocate(unsigned size, int flags);
    // slot 8, 0x0041CDB0 (ret 8): does nothing when +8 or the pointer is null,
    // else calls +8 as (p, flags).
    virtual void vf08_Free(void *p, int flags);

    __forceinline FreeFn GetFreeCallback() const
    {
        return pFreeFn;
    }

  protected:
    void *(__cdecl *pAllocFn)(unsigned size, const char *what,
                              int flags); // +4 (Init's default: 0x0041CDD0, calls malloc)
    void(__cdecl *pFreeFn)(void *p,
                           int flags); // +8 (Init's default: 0x0041CDE0, free)
};

} // namespace Fesl

// The library's allocator (Allocator::GetInstance).
extern Fesl::AllocatorImpl *DAT_00C1D9E0;
