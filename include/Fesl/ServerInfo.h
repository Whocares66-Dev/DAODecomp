#pragma once
// Fesl::ServerInfo: embedded at +0x088 of Fesl::TitleParameters (constructed in 0x00429830; dumped by 0x0041E980
// with header "  ServerInfo:\n"). Size 0x11C (next subobject FrameworkParameters begins at +0x1A4 in TitleParameters).
// No RTTI in the exe; vftable 0x00AE3368 has 20 slots (slots 0..18 setters/getters, slot 19 scalar deleting dtor 0x00423E80).
// Field and method names come from the dump format strings in 0x0041E980.
#include <stddef.h>
#include "Fesl/FeslUnknown_00423E80.h"

namespace Fesl {

class ServerInfo : public FeslUnknown_00423E80 {
public:
    virtual void SetClientString(const char* value);                    // slot 0, 0x00423D60 (copies up to 0x20 into +0x10)
    virtual const char* GetClientString() const;                        // slot 1, 0x00818630 (returns +0x10)
    virtual void SetFeslPort(int value);                                // slot 2, 0x00837BF0 (sets +0x04)
    virtual int GetFeslPort() const;                                    // slot 3, 0x00A222A0 (returns +0x04)
    virtual void SetEnvironment(int value);                             // slot 4, 0x0041E910 (sets +0x114)
    virtual int GetEnvironment() const;                                 // slot 5, 0x00423E40 (returns +0x114)
    virtual void SetUnk30(const char* value);                           // slot 6, 0x00423E50 (copies up to 0x20 into +0x30)
    virtual const char* GetUnk30() const;                               // slot 7, 0x0050FC90 (returns +0x30)
    virtual void SetFeslHostOverride(const char* host, int port);       // slot 8, 0x0041E880 (sets +0x04 and +0x50)
    // slot 9, ICF-folded at 0x00423E70 (returns +0x50)
    virtual const char* GetFeslHostOverride() const;
    virtual int GetFeslPortOverride() const;                            // slot 10, 0x00A222A0 (returns +0x04)
    virtual void SetMessengerHostOverride(const char* host, int port);  // slot 11, 0x0041E8B0 (sets +0x08 and +0x90)
    virtual const char* GetMessengerHostOverride() const;               // slot 12, 0x00537D70 (returns +0x90)
    virtual int GetMessengerPortOverride() const;                       // slot 13, 0x007B51E0 (returns +0x08)
    virtual void SetTheaterHostOverride(const char* host, int port);    // slot 14, 0x0041E8E0 (sets +0x0C and +0xD0)
    // slot 15, ICF-folded at 0x005B2470 (returns +0xD0)
    virtual const char* GetTheaterHostOverride() const;
    // slot 16, ICF-folded at 0x0053CC40 (returns +0x0C)
    virtual int GetTheaterPortOverride() const;
    virtual void SetSSLDisabled(bool value);                            // slot 17, 0x0041E960 (sets +0x110)
    virtual bool IsSSLDisabled() const;                                 // slot 18, 0x0041E970 (returns +0x110)
    virtual ~ServerInfo();                                              // slot 19, 0x00423E80 (scalar deleting)

    void Dump() const;                                                  // 0x0041E980

    int feslPort;                                                       // +0x004
    int messengerPortOverride;                                          // +0x008
    int theaterPortOverride;                                            // +0x00C
    char clientString[0x20];                                            // +0x010
    char unk30[0x20];                                                   // +0x030
    char feslHostOverride[0x40];                                        // +0x050
    char messengerHostOverride[0x40];                                   // +0x090
    char theaterHostOverride[0x40];                                     // +0x0D0
    bool sslDisabled;                                                   // +0x110
    char pad111[3];                                                     // +0x111
    int environment;                                                    // +0x114
    int serviceId360;                                                   // +0x118
};

typedef char Fesl__ServerInfo_off_clientString[offsetof(ServerInfo, clientString) == 0x10 ? 1 : -1];
typedef char Fesl__ServerInfo_off_unk30[offsetof(ServerInfo, unk30) == 0x30 ? 1 : -1];
typedef char Fesl__ServerInfo_off_feslHostOverride[offsetof(ServerInfo, feslHostOverride) == 0x50 ? 1 : -1];
typedef char Fesl__ServerInfo_off_messengerHostOverride[offsetof(ServerInfo, messengerHostOverride) == 0x90 ? 1 : -1];
typedef char Fesl__ServerInfo_off_theaterHostOverride[offsetof(ServerInfo, theaterHostOverride) == 0xD0 ? 1 : -1];
typedef char Fesl__ServerInfo_off_sslDisabled[offsetof(ServerInfo, sslDisabled) == 0x110 ? 1 : -1];
typedef char Fesl__ServerInfo_off_environment[offsetof(ServerInfo, environment) == 0x114 ? 1 : -1];
typedef char Fesl__ServerInfo_off_serviceId360[offsetof(ServerInfo, serviceId360) == 0x118 ? 1 : -1];
typedef char Fesl__ServerInfo_size[sizeof(ServerInfo) == 0x11C ? 1 : -1];

}
