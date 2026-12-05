// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/Debug.h"
#include "Fesl/ServiceRegistrar.h"
#include "Fesl/CoreServicesRegistration.h"
#include "Fesl/GameSummaryServiceRegistration.h"
#include "Fesl/RankingServiceRegistration.h"
#include "Fesl/AchievementManagerRegistration.h"
#include "Fesl/TelemetryManagerRegistration.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/DebugImpl.h"
#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

namespace Fesl
{
// FUNCTION: 0x0041F450
void ServiceRegistrar::Clear()
{
    RegisteredService *node = first;
    while (node)
    {
        RegisteredService *next = node->next;
        delete node;
        node = next;
    }
    node = otherFirst;
    while (node)
    {
        RegisteredService *next = node->next;
        delete node;
        node = next;
    }
    first = 0;
    last = 0;
    otherFirst = 0;
    otherLast = 0;
}

// FUNCTION: 0x0041F4A0
void ServiceRegistrar::FUN_0041F4A0(RegisteredService *node)
{
    if (!first)
    {
        last = node;
        first = node;
        return;
    }
    RegisteredService *existing = first;
    do
    {
        if (strcmp(existing->Name(), node->Name()) == 0)
        {
            delete node;
            return;
        }
        existing = existing->next;
    } while (existing);
    last->next = node;
    node->previous = last;
    last = node;
}

// FUNCTION: 0x0041F530
void ServiceRegistrar::FUN_0041F530(RegisteredService *node)
{
    if (!otherFirst)
    {
        otherLast = node;
        otherFirst = node;
        return;
    }
    RegisteredService *existing = otherFirst;
    do
    {
        if (strcmp(existing->Name(), node->Name()) == 0)
        {
            delete node;
            return;
        }
        existing = existing->next;
    } while (existing);
    otherLast->next = node;
    node->previous = otherLast;
    otherLast = node;
}

// FUNCTION: 0x0041F5C0
void ServiceRegistrar::InitializeInitTimeServices()
{
    for (RegisteredService *node = first; node; node = node->next)
        node->Initialize();
}

// FUNCTION: 0x0041F5E0
void ServiceRegistrar::ShutdownInitTimeServices()
{
    for (RegisteredService *node = last; node; node = node->previous)
        node->Shutdown();
}

// FUNCTION: 0x0041F600
void ServiceRegistrar::InitializeServices()
{
    for (RegisteredService *node = otherFirst; node; node = node->next)
        node->Initialize();
}

// FUNCTION: 0x0041F620
void ServiceRegistrar::ShutdownConnectTimeServices()
{
    for (RegisteredService *node = otherLast; node; node = node->previous)
        node->Shutdown();
}

// FUNCTION: 0x0041F640
void ServiceRegistrar::Dump() const
{
    Debug *log = DAT_00C1D9E8;
    log->Write("  ServiceRegistrar's Registered Services/Managers:\n");
    log->Write("\tServices Registered for Init-time:\n");
    RegisteredService *node = first;
    if (!node)
        log->Write("\t\tNONE\n");
    else
    {
        do
        {
            log->Printf(0, "\t\t%s\n", node->Name());
            node = node->next;
        } while (node);
    }
    log->Write("\tServices Registered for Connect-time:\n");
    node = otherFirst;
    if (!node)
        log->Write("\t\tNONE\n");
    else
    {
        do
        {
            log->Printf(0, "\t\t%s\n", node->Name());
            node = node->next;
        } while (node);
    }
}

// FUNCTION: 0x00421610 Fesl::RegisteredService::`scalar deleting destructor'

// FUNCTION: 0x004241F0
void ServiceRegistrar::RegisterCoreServices()
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    void *memory;
    if (DAT_00C1D9E0)
        memory = DAT_00C1D9E0->vf07_Allocate(sizeof(CoreServicesRegistration), 0);
    else
        memory = malloc(sizeof(CoreServicesRegistration));
    FUN_0041F530(memory ? new (memory) CoreServicesRegistration : 0);
}

// FUNCTION: 0x00424260
void ServiceRegistrar::RegisterGameSummaryService()
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    void *memory;
    if (DAT_00C1D9E0)
        memory = DAT_00C1D9E0->vf07_Allocate(sizeof(GameSummaryServiceRegistration), 0);
    else
        memory = malloc(sizeof(GameSummaryServiceRegistration));
    FUN_0041F530(memory ? new (memory) GameSummaryServiceRegistration : 0);
}

// FUNCTION: 0x004242D0
void ServiceRegistrar::RegisterRankingService()
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    void *memory;
    if (DAT_00C1D9E0)
        memory = DAT_00C1D9E0->vf07_Allocate(sizeof(RankingServiceRegistration), 0);
    else
        memory = malloc(sizeof(RankingServiceRegistration));
    FUN_0041F530(memory ? new (memory) RankingServiceRegistration : 0);
}

// FUNCTION: 0x00424340
void ServiceRegistrar::RegisterAchievementManager()
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    void *memory;
    if (DAT_00C1D9E0)
        memory = DAT_00C1D9E0->vf07_Allocate(sizeof(AchievementManagerRegistration), 0);
    else
        memory = malloc(sizeof(AchievementManagerRegistration));
    FUN_0041F4A0(memory ? new (memory) AchievementManagerRegistration : 0);
}

// FUNCTION: 0x004243B0
void ServiceRegistrar::RegisterTelemetryManager()
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    void *memory;
    if (DAT_00C1D9E0)
        memory = DAT_00C1D9E0->vf07_Allocate(sizeof(TelemetryManagerRegistration), 0);
    else
        memory = malloc(sizeof(TelemetryManagerRegistration));
    FUN_0041F4A0(memory ? new (memory) TelemetryManagerRegistration : 0);
}

} // namespace Fesl
