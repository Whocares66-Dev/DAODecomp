#pragma once

namespace Fesl
{

class TxnPacket;
class TxnService;

// The default interface at 0x00AE16D4 contains 14 slots. The no-op
// signatures below use the stack widths of their actual slot targets.
class NullLogger
{
  public:
    virtual ~NullLogger()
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
    virtual void vf18(int, const char *, const char *, const char *, const char *); // 0x0041CB20
    virtual void vf1C(int)                                                          // folded to 0x00455850
    {
    }
    virtual void vf20() // folded to 0x005BDCF0
    {
    }
    virtual int vf24(TxnPacket *, TxnService *) // folded to 0x00A21F90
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

    // The logger behind the static pointer at 0x00BF1DEC; the fallback instance
    // (0x00C1DA18) is constructed on first use (out-of-line copy at 0x00425C00).
    static __forceinline NullLogger *GetInstance();
};

NullLogger *FUN_00425C00(); // 0x00425C00: the out-of-line GetInstance

} // namespace Fesl

__forceinline Fesl::NullLogger *Fesl::NullLogger::GetInstance()
{
    static NullLogger fallback;
    static NullLogger *instance = &fallback;
    return instance;
}
