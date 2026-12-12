#pragma once

#include "Fesl/MemberCallback.h"

namespace Fesl
{

struct DomainPartition;

// Abstract interface, vftable 0x00AE1B78.
class HostResolver
{
  public:
    struct Callbacks : MemberCallback
    {
        __forceinline Callbacks() throw()
        {
            memset(storage.words, 0, sizeof(storage.words));
        }

        template <class Receiver, class Port, class Address>
        __forceinline Callbacks(Receiver *owner, void (Receiver::*method)(Port, Address))
            : MemberCallback(FUN_00431FA0, owner, &method, sizeof(method))
        {
        }
    };

    HostResolver();
    virtual ~HostResolver(); // scalar deleting 0x004231A0, emitted where the vftable is (no standalone body)
    virtual int Lookup(const char *host, int port, const Callbacks &callbacks) = 0;
    virtual int LookupService(const char *name, const char *unused, const char *suffix, int port,
                              const Callbacks &callbacks) = 0;
    virtual void vf0C(int first, int second, int port, const Callbacks &callbacks) = 0;
    virtual void vf10(const char *client, const char *locale, int port, const Callbacks &callbacks) = 0;
    virtual void SetDefaultHost(const char *host, int port) = 0;
    virtual void SetOverrideHost(const char *host, int port) = 0;
    virtual const char *GetOverrideHost() const = 0;
    virtual int GetOverridePort() const = 0;
    virtual DomainPartition *GetDomainPartition() = 0;
    virtual void SetDomainPartition(const DomainPartition &path) = 0;
};

} // namespace Fesl
