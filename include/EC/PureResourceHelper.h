#pragma once
class Resource;
namespace EC
{
// The abstract base of the per-extension resource processors that Resource::RegisterProcessor (0x004E6FC0)
// stores: RTTI class EC::PureResourceHelper, vftable 0x00B2B290 (slot 3 is Stub::ReturnTrue 0x004137C0).
// ReadOnFirstUse 0x004BE950 calls slot 1 with the bytes, their size, the resource and two out pointers (thiscall,
// ret 0x14) and slot 3; ~Resource 0x004BEAC0 and FreeWhenUnused 0x004BEDE0 call slot 2 with (bytes, length,
// resource), then slot 3. Slot 3 true: the helper kept the bytes in place; DDSResourceHelper's says no.
class PureResourceHelper
{
  public:
    virtual ~PureResourceHelper()
    {
    }
    virtual bool LoadResource(unsigned char *bytes, unsigned int size, Resource *resource, void **outObject,
                              unsigned int *outSize) = 0;
    virtual void FreeResource(void *bytes, unsigned int length, Resource *resource) = 0;
    virtual bool InPlace()
    {
        return true;
    }
};
} // namespace EC
