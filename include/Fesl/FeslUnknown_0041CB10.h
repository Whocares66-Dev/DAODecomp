#pragma once

namespace Fesl
{

// The default interface at 0x00AE16D4 contains 14 slots. The no-op
// signatures below use the stack widths of their actual slot targets.
class FeslUnknown_0041CB10
{
  public:
    virtual ~FeslUnknown_0041CB10()
    {
    } // 0x0041CB30
    // The default logger does nothing: its slots fold into the exe's empty and zero-returning stubs.
    virtual bool vf04(int, int, int) // folded to 0x004137D0
    {
        return false;
    }
    virtual void vf08(int) // folded to 0x00455850
    {
    }
    virtual void vf0C() // folded to 0x005BDCF0
    {
    }
    virtual void vf10(int, int, int, int, int, int, int, int); // 0x0041CB10
    virtual void vf14(int, int)                                // folded to 0x00738C90
    {
    }
    virtual void vf18(int, int, int, int, int); // 0x0041CB20
    virtual void vf1C(int)                      // folded to 0x00455850
    {
    }
    virtual void vf20() // folded to 0x005BDCF0
    {
    }
    virtual int vf24(int, int) // folded to 0x00A21F90
    {
        return 0;
    }
    virtual int vf28() // folded to 0x004137B0
    {
        return 0;
    }
    virtual int vf2C() // folded to 0x004137B0
    {
        return 0;
    }
    virtual void *vf30() // folded to 0x004137B0: the listener 0x00435AA0 adds to the connection manager's list
    {
        return 0;
    }
    virtual void vf34() // folded to 0x005BDCF0
    {
    }

    // The logger behind PTR_DAT_00BF1DEC; the fallback instance is constructed on
    // first use (out-of-line copy at 0x00425C00).
    static __forceinline FeslUnknown_0041CB10 *GetInstance();
};

FeslUnknown_0041CB10 *FUN_00425C00(); // 0x00425C00: the out-of-line GetInstance

} // namespace Fesl

extern Fesl::FeslUnknown_0041CB10 *PTR_DAT_00BF1DEC;

__forceinline Fesl::FeslUnknown_0041CB10 *Fesl::FeslUnknown_0041CB10::GetInstance()
{
    static FeslUnknown_0041CB10 fallback;
    return PTR_DAT_00BF1DEC;
}
