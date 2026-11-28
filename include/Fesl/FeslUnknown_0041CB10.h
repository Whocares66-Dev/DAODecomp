#pragma once

namespace Fesl
{

// The default interface at 0x00AE16D4 contains 14 slots. The no-op
// signatures below use the stack widths of their actual slot targets.
class FeslUnknown_0041CB10
{
  public:
    virtual ~FeslUnknown_0041CB10(); // 0x0041CB30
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
};

} // namespace Fesl
