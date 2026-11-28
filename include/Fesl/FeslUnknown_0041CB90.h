#pragma once

namespace Fesl
{

// Abstract base of TitleInfo, vftable 0x00AE1790. The destructor is the only
// concrete slot.
class FeslUnknown_0041CB90
{
  public:
    virtual void SetClientVersion(const char *value) = 0;
    virtual const char *GetClientVersion() const = 0;
    virtual void SetSKU(const char *value) = 0;
    virtual const char *GetSKU() const = 0;
    virtual void SetPlatformOverride(int value) = 0;
    virtual int GetPlatformOverride() const = 0;
    virtual void SetXb360TitleId(unsigned int value) = 0;
    virtual unsigned int GetXb360TitleId() const = 0;
    virtual void SetUnk38(const char *value) = 0;
    virtual const char *GetUnk38() const = 0;
    virtual void SetPS3SPID(const char *value) = 0;
    virtual const char *GetPS3SPID() const = 0;
    virtual void SetPS3TitleId(const char *value) = 0;
    virtual const char *GetPS3TitleId() const = 0;
    virtual void SetPS3CommunicationId(const char *value) = 0;
    virtual const char *GetPS3CommunicationId() const = 0;
    virtual void SetPS3ContentMinimumAge(int value) = 0;
    virtual int GetPS3ContentMinimumAge() const = 0;
    virtual void SetXb360MultiSessionsCheck(bool value) = 0;
    virtual bool GetXb360MultiSessionsCheck() const = 0;
    virtual ~FeslUnknown_0041CB90(); // 0x0041CB90 (scalar deleting)
};

typedef char FeslUnknown_0041CB90_size[sizeof(FeslUnknown_0041CB90) == 4 ? 1 : -1];

} // namespace Fesl
