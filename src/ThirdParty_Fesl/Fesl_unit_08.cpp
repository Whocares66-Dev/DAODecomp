// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/TitleParametersImpl.h"
#include <intrin.h>

struct FrameworkParamsFields
{
    virtual void v0();
    virtual void v4();
    virtual void v8();
    virtual void SetPS3SysutilCallback(bool, int);
    unsigned options;
    int ps3SysutilCallbackSlot;
    int packetFragmentationSize;
    int maxTelemetryEvents;
    int maxDefaultSimultaneousTxnCount;
    int extra;
    char pad1C[0x10];
    int maxActiveNpIdLookups;
    int npIdLookupThreadPriority;
};

struct ClubParamsFields
{
    void *vtable;
    char **clubAttributes;
    unsigned clubAttributeCount;
    char **clubMemberAttributes;
    unsigned clubMemberAttributeCount;
    int maxMyClubCount;
};

// Configures the FESL components, resets the receiver's lists and sets the default flags.
// From src/ThirdParty_Fesl/0x0042E1F0_FUN_0042E1F0.cpp
// FUNCTION: 0x0042E1F0
void Fesl::TitleParametersImpl::Init(const char *sku, const char *version, const char *clientString, int port,
                                     int environment)
{
    Fesl::TitleInfoImpl &first = titleInfo;
    first.SetClientVersion(version);
    first.SetSKU(sku);
    first.xb360TitleId = 0;
    first.ps3TitleId[0] = 0;
    first.ps3Spid[0] = 0;
    first.ps3CommunicationId[0] = 0;
    first.ps3ContentMinimumAge = 0;
    first.xb360MultiSessionsCheck = true;
    first.platformOverride = 0;

    Fesl::ServerInfoImpl &second = serverInfo;
    second.feslPort = port;
    second.sslDisabled = false;
    second.SetClientString(clientString);
    second.clientType[0] = 0;
    second.SetEnvironment(environment);
    second.feslHostOverride[0] = 0;
    second.messengerHostOverride[0] = 0;
    second.theaterHostOverride[0] = 0;
    second.messengerPortOverride = 0;
    second.theaterPortOverride = 0;

    FrameworkParamsFields &third = *reinterpret_cast<FrameworkParamsFields *>(&frameworkParameters);
    third.options = 0;
    third.SetPS3SysutilCallback(true, 3);
    third.packetFragmentationSize = 0x1fa0;
    third.maxDefaultSimultaneousTxnCount = 0x80;
    third.maxTelemetryEvents = 0x400;
    third.extra = 0;
    third.maxActiveNpIdLookups = 4;
    third.npIdLookupThreadPriority = 0;

    registrar.Clear();
    registrar.RegisterCoreServices();
    achievementManagerParameters.offlineAwardIds = 0;
    achievementManagerParameters.offlineAwardIdCount = 0;

    volatile unsigned &flagsA = associationManagerParameters.flags04;
    volatile unsigned &flagsB = associationManagerParameters.flags08;
    flagsA = 0;
    flagsA &= ~1u;
    flagsA &= ~2u;
    flagsA |= 4;
    flagsA &= ~8u;

    flagsB = 0;
    _ReadWriteBarrier();
    flagsB |= 1;
    flagsB |= 2;
    flagsB |= 4;
    flagsB |= 8;

    ClubParamsFields &club = *reinterpret_cast<ClubParamsFields *>(&clubManagerParameters);
    club.clubAttributeCount = 0;
    club.clubAttributes = 0;
    club.clubMemberAttributeCount = 0;
    club.clubMemberAttributes = 0;
    club.maxMyClubCount = 1;
    _ReadWriteBarrier();
    gameManagerParameters.Reset();
}
