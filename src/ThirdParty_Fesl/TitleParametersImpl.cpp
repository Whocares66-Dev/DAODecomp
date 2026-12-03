// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/Debug.h"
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

extern const char DAT_00AE4158[];

// FUNCTION: 0x0041CB90 Fesl::TitleInfo::`scalar deleting destructor'

// FUNCTION: 0x0041CBB0 Fesl::FrameworkParameters::`scalar deleting destructor'

// FUNCTION: 0x0041CBD0 Fesl::AchievementManagerParameters::`scalar deleting destructor'

// FUNCTION: 0x0041CBF0 Fesl::AssociationManagerParameters::`scalar deleting destructor'

// FUNCTION: 0x0041CC50 Fesl::TitleParameters::`scalar deleting destructor'

// FUNCTION: 0x00423E80 Fesl::ServerInfo::`scalar deleting destructor'

// FUNCTION: 0x004240A0 Fesl::GameManagerParameters::`scalar deleting destructor'

// The members construct themselves: only their vftables and the zeroed fields of the lookup options, the
// registrar and the association parameters are written.
// FUNCTION: 0x00429830
Fesl::TitleParametersImpl::TitleParametersImpl()
{
}

// FUNCTION: 0x004298D0
void *Fesl::TitleParametersImpl::GetServerInfo()
{
    return &serverInfo;
}

// FUNCTION: 0x004298E0
void *Fesl::TitleParametersImpl::GetFrameworkParameters()
{
    return &frameworkParameters;
}

// FUNCTION: 0x004298F0
void *Fesl::TitleParametersImpl::GetAchievementManagerParameters()
{
    return &achievementManagerParameters;
}

// FUNCTION: 0x00429900
void *Fesl::TitleParametersImpl::GetAssociationManagerParameters()
{
    return &associationManagerParameters;
}

// FUNCTION: 0x00429910
void *Fesl::TitleParametersImpl::GetClubManagerParameters()
{
    return &clubManagerParameters;
}

// FUNCTION: 0x00429920
void *Fesl::TitleParametersImpl::GetGameManagerParameters()
{
    return &gameManagerParameters;
}

// FUNCTION: 0x00429930
void *Fesl::TitleParametersImpl::GetSubobject1D8()
{
    return &registrar;
}

// FUNCTION: 0x00429940 Fesl::TitleParametersImpl::~TitleParametersImpl

// FUNCTION: 0x00429AF0 Fesl::ServiceRegistrar::`scalar deleting destructor'

// FUNCTION: 0x004299C0
void Fesl::TitleParametersImpl::Dump(const char *name)
{
    Debug *log = DAT_00C1D9E8;
    log->Printf(0, DAT_00AE4158, name);
    log->Write("---------------------------------------\n");
    serverInfo.Dump();
    log->Write("\n");
    titleInfo.Dump();
    log->Write("\n");
    frameworkParameters.Dump();
    log->Write("\n");
    registrar.Dump();
    log->Write("\n");
    achievementManagerParameters.Dump();
    log->Write("\n");
    Debug *associationLog = DAT_00C1D9E8;
    associationLog->Write("  AssociationManagerParameters:\n");
    associationLog->Printf(
        0, "\tRECENT_PLAYERS_LIST:\n\t\tPresence: %s\n",
        associationManagerParameters.HasRecentPlayersPresence()
            ? "YES"
            : "NO");
    log->Write("\n");
    clubManagerParameters.Dump();
    log->Write("\n");
    gameManagerParameters.Dump();
    log->Write("---------------------------------------\n");
}

// Initializes the global title parameters through the Fesl allocator.
// FUNCTION: 0x0042E1A0 Fesl::TitleParametersImpl::`scalar deleting destructor'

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

// The const overloads have the same code; the linker folded each with its non-const twin (slots 3, 5, ... 13).
const void *Fesl::TitleParametersImpl::GetServerInfo() const
{
    return &serverInfo;
}

const void *Fesl::TitleParametersImpl::GetFrameworkParameters() const
{
    return &frameworkParameters;
}

const void *Fesl::TitleParametersImpl::GetAchievementManagerParameters() const
{
    return &achievementManagerParameters;
}

const void *Fesl::TitleParametersImpl::GetAssociationManagerParameters() const
{
    return &associationManagerParameters;
}

const void *Fesl::TitleParametersImpl::GetClubManagerParameters() const
{
    return &clubManagerParameters;
}

const void *Fesl::TitleParametersImpl::GetGameManagerParameters() const
{
    return &gameManagerParameters;
}
