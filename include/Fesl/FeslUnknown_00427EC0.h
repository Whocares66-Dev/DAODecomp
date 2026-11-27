#pragma once

#include "Fesl/DomainPartition.h"
#include "Fesl/FeslUnknown_0041D440.h"
#include "Fesl/FeslUnknown_004231A0.h"
#include <string.h>

namespace DirtySDK { struct HostentT; }

namespace Fesl {

class FeslUnknown_0042F830;

// Hostname lookup manager. 0x00428400 allocates 0x17C bytes. Its
// constructor at 0x00427EC0 initializes the four lookup entries.
class FeslUnknown_00427EC0 : public FeslUnknown_004231A0, public FeslUnknown_0041D440 {
public:
    explicit FeslUnknown_00427EC0(FeslUnknown_0042F830* hub); // 0x00427EC0
    virtual ~FeslUnknown_00427EC0();
    virtual int Lookup(const char* host, int first, int second);
    virtual int FUN_00427F60(const char* name, int unused, const char* suffix, int first, int second); // 0x00427F60
    virtual void vf0C(int first, int second, int third, int fourth);
    virtual void vf10(int first, int second, int third, int fourth);
    virtual void SetDefaultHost(const char* host, int port);
    virtual void SetOverrideHost(const char* host, int port);
    virtual const char* GetOverrideHost() const;
    virtual int GetOverridePort() const;
    virtual DomainPartition* GetDomainPartition();
    virtual void SetDomainPartition(const DomainPartition& path);
    virtual void vf04(int value);

private:
    struct Entry;
    typedef void (__cdecl *Callback)(Entry*, int, int);

    struct Payload {
        void* context;
        unsigned char bytes[16];

        __forceinline Payload() throw()
        {
            memset(bytes, 0, sizeof(bytes));
        }
    };

    struct Callbacks {
        Callback callback;
        Payload payload;

        __forceinline void Clear()
        {
            callback = 0;
            payload.context = 0;
            memset(payload.bytes, 0, sizeof(payload.bytes));
        }
    };

    struct Entry {
        Callbacks callbacks;
        int port;
        DirtySDK::HostentT* lookup;

        __forceinline Entry() throw()
        {
            callbacks.Clear();
            port = 0;
            lookup = 0;
        }
    };

    Entry entries[4];
    int count;
    FeslUnknown_0042F830* hub;
    char defaultHost[64];
    char overrideHost[64];
    int defaultPort;
    int overridePort;
    DomainPartition path;
};

typedef char FeslUnknown_00427EC0_size[sizeof(FeslUnknown_00427EC0) == 0x17C ? 1 : -1];

} // namespace Fesl
