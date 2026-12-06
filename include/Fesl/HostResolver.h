#pragma once

#include <string.h>

namespace Fesl
{

struct DomainPartition;

// Abstract interface, vftable 0x00AE1B78.
class HostResolver
{
  public:
    struct Callbacks;
    typedef void(__cdecl *Callback)(Callbacks *, int, int);

    struct Payload
    {
        void *context;
        union {
            unsigned char bytes[16];
            void(__cdecl *fallback)(int, int);
        };

        __forceinline Payload() throw()
        {
            memset(bytes, 0, sizeof(bytes));
        }
    };

    struct Callbacks
    {
        Callbacks()
        {
        }
        Callback callback;
        Payload payload;

        __forceinline void Clear()
        {
            callback = 0;
            payload.context = 0;
            memset(payload.bytes, 0, sizeof(payload.bytes));
        }
    };

    HostResolver()
    {
    }
    virtual ~HostResolver()
    {
    } // scalar deleting 0x004231A0, emitted where the vftable is (no standalone body)
    virtual int Lookup(const char *host, int port, const Callbacks &callbacks) = 0;
    virtual int LookupService(const char *name, const char *unused, const char *suffix, int port,
                              const Callbacks &callbacks) = 0;
    virtual void vf0C(int first, int second, int port, const Callbacks &callbacks) = 0;
    virtual void vf10(int first, int second, int port, const Callbacks &callbacks) = 0;
    virtual void SetDefaultHost(const char *host, int port) = 0;
    virtual void SetOverrideHost(const char *host, int port) = 0;
    virtual const char *GetOverrideHost() const = 0;
    virtual int GetOverridePort() const = 0;
    virtual DomainPartition *GetDomainPartition() = 0;
    virtual void SetDomainPartition(const DomainPartition &path) = 0;
};

} // namespace Fesl
