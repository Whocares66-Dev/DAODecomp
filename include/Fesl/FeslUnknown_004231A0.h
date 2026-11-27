#pragma once

namespace Fesl {

struct DomainPartition;

// Abstract interface, vftable 0x00AE1B78.
class FeslUnknown_004231A0 {
public:
    virtual ~FeslUnknown_004231A0(); // 0x004231A0 (scalar deleting)
    virtual int Lookup(const char* host, int first, int second) = 0;
    virtual int FUN_00427F60(const char* name, int unused, const char* suffix, int first, int second) = 0;
    virtual void vf0C(int first, int second, int third, int fourth) = 0;
    virtual void vf10(int first, int second, int third, int fourth) = 0;
    virtual void SetDefaultHost(const char* host, int port) = 0;
    virtual void SetOverrideHost(const char* host, int port) = 0;
    virtual const char* GetOverrideHost() const = 0;
    virtual int GetOverridePort() const = 0;
    virtual DomainPartition* GetDomainPartition() = 0;
    virtual void SetDomainPartition(const DomainPartition& path) = 0;
};

} // namespace Fesl
