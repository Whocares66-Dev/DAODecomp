// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "ServiceHubImpl.h"
#include "Fesl/ListenerSlot.h"
#include "Fesl/AchievementManagerListener.h"
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/TitleParametersImpl.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/FeslDateTime.h"
#include "Fesl/FeslUnknown_00436F30.h"
#include "Fesl/AchievementRecord.h"
#include "Fesl/NextChunkReader.h"
#include "Fesl/AchievementRecordReader.h"
#include <intrin.h>
#include <string.h>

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

struct AssociationParamsFields
{
    void *vtable;
    volatile unsigned flagsA;
    volatile unsigned flagsB;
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

struct TitleParametersHelper : Fesl::TitleParametersImpl
{
    void FUN_0042E1F0(const char *sku, const char *version, const char *clientString, int port, int environment);
};

// Configures the FESL components, resets the receiver's lists and sets the default flags.
// From src/ThirdParty_Fesl/0x0042E1F0_FUN_0042E1F0.cpp
// FUNCTION: 0x0042E1F0
void TitleParametersHelper::FUN_0042E1F0(const char *sku, const char *version, const char *clientString, int port,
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

    registrar.FUN_0041F450();
    registrar.FUN_004241F0();
    achievementManagerParameters.offlineAwardIds = 0;
    achievementManagerParameters.offlineAwardIdCount = 0;

    AssociationParamsFields &assoc = *reinterpret_cast<AssociationParamsFields *>(&associationManagerParameters);
    assoc.flagsA = 0;
    assoc.flagsA &= ~1u;
    assoc.flagsA &= ~2u;
    assoc.flagsA |= 4;
    assoc.flagsA &= ~8u;

    assoc.flagsB = 0;
    _ReadWriteBarrier();
    assoc.flagsB |= 1;
    assoc.flagsB |= 2;
    assoc.flagsB |= 4;
    assoc.flagsB |= 8;

    ClubParamsFields &club = *reinterpret_cast<ClubParamsFields *>(&clubManagerParameters);
    club.clubAttributeCount = 0;
    club.clubAttributes = 0;
    club.clubMemberAttributeCount = 0;
    club.clubMemberAttributes = 0;
    club.maxMyClubCount = 1;
    _ReadWriteBarrier();
    gameManagerParameters.FUN_0041F070();
}

// The award's default constructor as the achievement units expand it.
__forceinline Fesl::FeslUnknown_00436F30::FeslUnknown_00436F30()
{
    key[0] = 0;
    name[0] = 0;
    count = 0;
}

int FUN_0041E7B0(int type, int key, const char *text);

struct AchievementManagerCallbacks : Fesl::AchievementManagerImpl
{
    void FUN_0043BBD0(Fesl::TxnPacket *owner, int unused);
};

// Copies response achievements into the pending list and queues completion.
// From src/ThirdParty_Fesl/0x0043BBD0_FUN_0043BBD0.cpp
// FUNCTION: 0x0043BBD0
void AchievementManagerCallbacks::FUN_0043BBD0(Fesl::TxnPacket *owner, int unused)
{
    if (!owner->HasError())
    {
        Fesl::NextChunkReader chunks(owner);
        // The achievement records are read through the shared record walk (0x004263A0) over the chunk reader.
        Fesl::AchievementRecordReader &iterator = reinterpret_cast<Fesl::AchievementRecordReader &>(chunks);
        Fesl::AchievementRecord achievement;
        while (iterator.ReadNextAchievement(&achievement))
        {
            Fesl::FeslUnknown_00436F30 record;
            strncpy(record.name, achievement.name, 32);
            Fesl::GroupMap::iterator p = groups.begin();
            Fesl::GroupMap::iterator last = groups.end();
            for (; p != last; ++p)
            {
                void *found = p->second.FUN_00439AD0(achievement.name);
                if (found)
                {
                    const char *name = reinterpret_cast<const char *>(found) + 0x18;
                    if (name == 0)
                        record.key[0] = 0;
                    else
                        strncpy(record.key, name, 32);
                    record.count = achievement.count;
                    record.owner = achievement.owner;
                    record.date = achievement.date;
                    ownedGrants.values.push_back(record);
                    break;
                }
            }
        }
        if (!ownedGrants.Count())
            FUN_0041E7B0(0x41434849, 0x45564e5a, 0);
        Fesl::AchievementManagerImpl *errors = static_cast<Fesl::AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
        callbacks.FUN_00438090(
            (Fesl::ListenerList::Callback1)Fesl::ListenerSlot(&Fesl::AchievementManagerListener::OnAwardsRetrieved),
            errors->FUN_00437650(0));
    }
    else
    {
        int code = owner->GetStatus();
        Fesl::AchievementManagerImpl *errors = static_cast<Fesl::AchievementManagerImpl *>(DAT_00C1D9E4->GetManager0());
        callbacks.FUN_00438090(
            (Fesl::ListenerList::Callback1)Fesl::ListenerSlot(&Fesl::AchievementManagerListener::OnAwardsRetrieved),
            errors->FUN_00437650(code));
    }
}
