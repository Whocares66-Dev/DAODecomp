#pragma once
// Fesl::Allocator: the FESL library's allocator singleton (pointer at
// 0x00C1D9E0; GetInstance 0x00422470, Init 0x00426A10, Shutdown 0x004269C0). No
// RTTI in the exe, so everything below is read from the instructions.
//
// Size 0xC: Init allocates `push 0xC` with operator new (0x00426A4B,
// 0x008E47AA) or through the caller's allocation callback (`push 0xC; call
// esi`, 0x00426A29). Both paths store the vftable 0x00AE2DD4 at +0 (0x00426A3E,
// 0x00426A67), the allocation callback at +4 and the free callback at +8.
// vftable 0x00AE2DD4, 9 slots (the word after the ninth is string data): the
// destructor 0x0041CB70 stores the vftable 0x00AE1770 of an unnamed abstract
// base (slot 0 = the same function, 6 purecall slots after it); that base has
// no RTTI here and is not modelled.

namespace Fesl
{

class Allocator
{
  public:
    virtual ~Allocator() {} // slot 0, 0x0041CB70 (scalar deleting destructor)
    virtual void vf01_00837BF0(void *(__cdecl *allocFn)(unsigned size, const char *what,
                                                        int flags));       // stores +4, ret 4
    virtual void vf02_0041CD70(void(__cdecl *freeFn)(void *p, int flags)); // stores +8, ret 4
    virtual int vf03_004137B0();                                           // Stub::ReturnZero
    virtual int vf04_004137B0();                                           // Stub::ReturnZero
    virtual void vf05_00455850(int);                                       // Stub::NoOp_4
    virtual void vf06_00455850(int);                                       // Stub::NoOp_4
    // slot 7, 0x0041CD80 (ret 8): returns 0 when +4 is null, else calls it as
    // (size, string at 0x00ADFF52, flags).
    virtual void *vf07_Allocate(unsigned size, int flags);
    // slot 8, 0x0041CDB0 (ret 8): does nothing when +8 or the pointer is null,
    // else calls +8 as (p, flags).
    virtual void vf08_Free(void *p, int flags);

    typedef void *(__cdecl *AllocFn)(unsigned size, const char *what, int flags);
    typedef void(__cdecl *FreeFn)(void *p, int flags);

    static void Init(AllocFn allocFn, FreeFn freeFn); // 0x00426A10
    static Allocator *GetInstance();                  // 0x00422470
    static void Shutdown();                           // 0x004269C0

    __forceinline FreeFn GetFreeCallback() const
    {
        return pFreeFn;
    }

  protected:
    void *(__cdecl *pAllocFn)(unsigned size, const char *what,
                              int flags); // +4 (Init's default: 0x0041CDD0, a jump into operator new)
    void(__cdecl *pFreeFn)(void *p,
                           int flags); // +8 (Init's default: 0x0041CDE0, free)
};

typedef char Fesl_Allocator_size_0xC[sizeof(Allocator) == 0xC ? 1 : -1];

} // namespace Fesl
