#pragma once

namespace Fesl
{

// The default interface at 0x00AE16D4 contains 14 slots. The no-op
// signatures below use the stack widths of their actual slot targets.
class FeslUnknown_0041CB10
{
  public:
    virtual ~FeslUnknown_0041CB10() {} // 0x0041CB30
    virtual bool vf04(int, int, int);
    virtual void vf08(int);
    virtual void vf0C();
    virtual void vf10(int, int, int, int, int, int, int, int); // 0x0041CB10
    virtual void vf14(int, int);
    virtual void vf18(int, int, int, int, int); // 0x0041CB20
    virtual void vf1C(int);
    virtual void vf20();
    virtual int vf24(int, int);
    virtual int vf28();
    virtual int vf2C();
    virtual int vf30();
    virtual void vf34();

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
