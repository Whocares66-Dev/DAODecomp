#pragma once

namespace Fesl
{
class FeslDateTime;
class FeslUnknown_00422490;

// The 15-slot abstract interface at 0x00AE5564 is restored by 0x00438FB0.
// The concrete table at 0x00AE5684 supplies the signatures below.
class FeslUnknown_00436F10
{
  public:
    virtual ~FeslUnknown_00436F10() // 0x00436F10 (scalar deleting)
    {
    }
    virtual const char *GetText() const = 0;
    virtual const char *vf08() const = 0;
    virtual bool vf0C(char *key, char *out, unsigned size) = 0;
    virtual const void *vf10() const = 0;
    virtual bool vf14() = 0;
    virtual int vf18() = 0;
    virtual bool HasDate() = 0;
    virtual const FeslDateTime *GetDate() = 0;
    virtual void vf24(int value) = 0;
    virtual FeslUnknown_00422490 *vf28() = 0;
    virtual void vf2C() = 0;
    virtual void vf30() = 0;
    virtual void vf34() = 0;
    virtual void vf38() = 0;
};
} // namespace Fesl
