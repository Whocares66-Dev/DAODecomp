#pragma once

namespace Fesl
{

// Abstract base of ServerInfo, vftable 0x00AE17E8. The destructor is the only
// concrete slot.
class FeslUnknown_00423E80
{
  public:
    virtual void SetClientString(const char *value) = 0;
    virtual const char *GetClientString() const = 0;
    virtual void SetFeslPort(int value) = 0;
    virtual int GetFeslPort() const = 0;
    virtual void SetEnvironment(int value) = 0;
    virtual int GetEnvironment() const = 0;
    virtual void SetUnk30(const char *value) = 0;
    virtual const char *GetUnk30() const = 0;
    virtual void SetFeslHostOverride(const char *host, int port) = 0;
    virtual const char *GetFeslHostOverride() const = 0;
    virtual int GetFeslPortOverride() const = 0;
    virtual void SetMessengerHostOverride(const char *host, int port) = 0;
    virtual const char *GetMessengerHostOverride() const = 0;
    virtual int GetMessengerPortOverride() const = 0;
    virtual void SetTheaterHostOverride(const char *host, int port) = 0;
    virtual const char *GetTheaterHostOverride() const = 0;
    virtual int GetTheaterPortOverride() const = 0;
    virtual void SetSSLDisabled(bool value) = 0;
    virtual bool IsSSLDisabled() const = 0;
    virtual ~FeslUnknown_00423E80(); // 0x00423E80 (scalar deleting)
};

typedef char FeslUnknown_00423E80_size[sizeof(FeslUnknown_00423E80) == 4 ? 1 : -1];

} // namespace Fesl
