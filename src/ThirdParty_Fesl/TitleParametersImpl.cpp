// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/AchievementManagerParametersImpl.h"
#include "Fesl/AssociationManagerParametersImpl.h"
#include "Fesl/ClubManagerParametersImpl.h"
#include "Fesl/DebugImpl.h"
#include "Fesl/ServiceRegistrar.h"
#include "Fesl/FrameworkParametersImpl.h"
#include "Fesl/GameManagerParametersImpl.h"
#include "Fesl/ServerInfoImpl.h"
#include "Fesl/TitleInfoImpl.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/TitleParametersImpl.h"
#include <new>
#include <stdio.h>
#include <stdlib.h>

extern Fesl::AllocatorImpl *DAT_00C1D9E0;
extern Fesl::Debug *DAT_00C1D9E8;
extern const char DAT_00AE4158[];
extern Fesl::TitleParametersImpl *DAT_00C1DA08;

// FUNCTION: 0x004298D0
void *Fesl::TitleParametersImpl::GetServerInfo()
{
    return serverInfo;
}

// FUNCTION: 0x004298E0
void *Fesl::TitleParametersImpl::GetFrameworkParameters()
{
    return frameworkParameters;
}

// FUNCTION: 0x004298F0
void *Fesl::TitleParametersImpl::GetAchievementManagerParameters()
{
    return achievementManagerParameters;
}

// FUNCTION: 0x00429900
void *Fesl::TitleParametersImpl::GetAssociationManagerParameters()
{
    return associationManagerParameters;
}

// FUNCTION: 0x00429910
void *Fesl::TitleParametersImpl::GetClubManagerParameters()
{
    return clubManagerParameters;
}

// FUNCTION: 0x00429920
void *Fesl::TitleParametersImpl::GetGameManagerParameters()
{
    return gameManagerParameters;
}

// FUNCTION: 0x00429930
void *Fesl::TitleParametersImpl::GetSubobject1D8()
{
    return unk1D8;
}

// FUNCTION: 0x004299C0
void Fesl::TitleParametersImpl::Dump(const char *name)
{
    Debug *log = DAT_00C1D9E8;
    log->Printf(0, DAT_00AE4158, name);
    log->Write("---------------------------------------\n");
    reinterpret_cast<const ServerInfoImpl *>(serverInfo)->Dump();
    log->Write("\n");
    reinterpret_cast<const TitleInfoImpl *>(titleInfo)->Dump();
    log->Write("\n");
    reinterpret_cast<const FrameworkParametersImpl *>(frameworkParameters)->Dump();
    log->Write("\n");
    reinterpret_cast<const ServiceRegistrar *>(unk1D8)->Dump();
    log->Write("\n");
    reinterpret_cast<const AchievementManagerParametersImpl *>(achievementManagerParameters)->Dump();
    log->Write("\n");
    Debug *associationLog = DAT_00C1D9E8;
    associationLog->Write("  AssociationManagerParameters:\n");
    associationLog->Printf(
        0, "\tRECENT_PLAYERS_LIST:\n\t\tPresence: %s\n",
        reinterpret_cast<const AssociationManagerParametersImpl *>(associationManagerParameters)->HasRecentPlayersPresence()
            ? "YES"
            : "NO");
    log->Write("\n");
    reinterpret_cast<const ClubManagerParametersImpl *>(clubManagerParameters)->Dump();
    log->Write("\n");
    reinterpret_cast<GameManagerParametersImpl *>(gameManagerParameters)->Dump();
    log->Write("---------------------------------------\n");
}

// Initializes the global title parameters through the Fesl allocator.
// FUNCTION: 0x0042E130
void FUN_0042E130()
{
    if (!DAT_00C1DA08)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        void *memory;
        if (DAT_00C1D9E0)
            memory = DAT_00C1D9E0->vf07_Allocate(sizeof(Fesl::TitleParametersImpl), 0);
        else
            memory = malloc(sizeof(Fesl::TitleParametersImpl));
        if (memory)
            DAT_00C1DA08 = new (memory) Fesl::TitleParametersImpl;
        else
            DAT_00C1DA08 = 0;
    }
}
