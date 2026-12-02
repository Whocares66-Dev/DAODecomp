#pragma once

namespace Fesl
{

// The Debug destructor restores this interface at 0x00AE16A4.
class FeslUnknown_0041CAD0
{
  public:
    virtual void SetOutputCallback(int unk, void(__cdecl *callback)(int, const char *)) = 0;
    virtual void SetFlushCallback(void (*callback)()) = 0;
    virtual void Enable() = 0;
    virtual void Disable() = 0;
    virtual void Write(const char *text) = 0;
    virtual void __cdecl Printf(unsigned size, const char *fmt, ...) = 0;
    virtual int vf18(const char *expr, const char *file, int line) = 0;
    virtual int vf1C(const char *expr, const char *file, int line) = 0;
    virtual int vf20(int error, const char *source, const char *file, long line) = 0;
    virtual bool HasOutputCallback() const = 0;
    virtual bool vf28() = 0;
    virtual ~FeslUnknown_0041CAD0()
    {
    } // 0x0041CAD0 (scalar deleting)
};

} // namespace Fesl
