// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/FeslUnknown_0041F450.h"
#include "Fesl/FeslUnknown_0041F700.h"
#include "Fesl/FeslUnknown_0041F7B0.h"
#include "Fesl/FeslUnknown_0041F7F0.h"
#include "Fesl/FeslUnknown_0041F830.h"
#include "Fesl/FeslUnknown_0041F890.h"
#include "Fesl/Allocator.h"
#include "Fesl/Debug.h"
#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern Fesl::Allocator *DAT_00C1D9E0;
extern Fesl::Debug *DAT_00C1D9E8;

namespace Fesl
{

// FUNCTION: 0x0041F450
void FeslUnknown_0041F450::FUN_0041F450()
{
    FeslUnknown_00421610 *node = first;
    while (node)
    {
        FeslUnknown_00421610 *next = node->next;
        delete node;
        node = next;
    }
    node = otherFirst;
    while (node)
    {
        FeslUnknown_00421610 *next = node->next;
        delete node;
        node = next;
    }
    first = 0;
    last = 0;
    otherFirst = 0;
    otherLast = 0;
}

// FUNCTION: 0x0041F4A0
void FeslUnknown_0041F450::FUN_0041F4A0(FeslUnknown_00421610 *node)
{
    if (!first)
    {
        last = node;
        first = node;
        return;
    }
    FeslUnknown_00421610 *existing = first;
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
void FeslUnknown_0041F450::FUN_0041F530(FeslUnknown_00421610 *node)
{
    if (!otherFirst)
    {
        otherLast = node;
        otherFirst = node;
        return;
    }
    FeslUnknown_00421610 *existing = otherFirst;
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
void FeslUnknown_0041F450::FUN_0041F5C0()
{
    for (FeslUnknown_00421610 *node = first; node; node = node->next)
        node->Initialize();
}

// FUNCTION: 0x0041F5E0
void FeslUnknown_0041F450::FUN_0041F5E0()
{
    for (FeslUnknown_00421610 *node = last; node; node = node->previous)
        node->Shutdown();
}

// FUNCTION: 0x0041F600
void FeslUnknown_0041F450::FUN_0041F600()
{
    for (FeslUnknown_00421610 *node = otherFirst; node; node = node->next)
        node->Initialize();
}

// FUNCTION: 0x0041F620
void FeslUnknown_0041F450::FUN_0041F620()
{
    for (FeslUnknown_00421610 *node = otherLast; node; node = node->previous)
        node->Shutdown();
}

// FUNCTION: 0x0041F640
void FeslUnknown_0041F450::Dump() const
{
    Debug *log = DAT_00C1D9E8;
    log->Write("  ServiceRegistrar's Registered Services/Managers:\n");
    log->Write("\tServices Registered for Init-time:\n");
    FeslUnknown_00421610 *node = first;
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

// FUNCTION: 0x004241F0
void FeslUnknown_0041F450::FUN_004241F0()
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    void *memory;
    if (DAT_00C1D9E0)
        memory = DAT_00C1D9E0->vf07_Allocate(sizeof(FeslUnknown_0041F700), 0);
    else
        memory = malloc(sizeof(FeslUnknown_0041F700));
    FUN_0041F530(memory ? new (memory) FeslUnknown_0041F700 : 0);
}

// FUNCTION: 0x00424260
void FeslUnknown_0041F450::FUN_00424260()
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    void *memory;
    if (DAT_00C1D9E0)
        memory = DAT_00C1D9E0->vf07_Allocate(sizeof(FeslUnknown_0041F7B0), 0);
    else
        memory = malloc(sizeof(FeslUnknown_0041F7B0));
    FUN_0041F530(memory ? new (memory) FeslUnknown_0041F7B0 : 0);
}

// FUNCTION: 0x004242D0
void FeslUnknown_0041F450::FUN_004242D0()
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    void *memory;
    if (DAT_00C1D9E0)
        memory = DAT_00C1D9E0->vf07_Allocate(sizeof(FeslUnknown_0041F7F0), 0);
    else
        memory = malloc(sizeof(FeslUnknown_0041F7F0));
    FUN_0041F530(memory ? new (memory) FeslUnknown_0041F7F0 : 0);
}

// FUNCTION: 0x00424340
void FeslUnknown_0041F450::FUN_00424340()
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    void *memory;
    if (DAT_00C1D9E0)
        memory = DAT_00C1D9E0->vf07_Allocate(sizeof(FeslUnknown_0041F830), 0);
    else
        memory = malloc(sizeof(FeslUnknown_0041F830));
    FUN_0041F4A0(memory ? new (memory) FeslUnknown_0041F830 : 0);
}

// FUNCTION: 0x004243B0
void FeslUnknown_0041F450::FUN_004243B0()
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    void *memory;
    if (DAT_00C1D9E0)
        memory = DAT_00C1D9E0->vf07_Allocate(sizeof(FeslUnknown_0041F890), 0);
    else
        memory = malloc(sizeof(FeslUnknown_0041F890));
    FUN_0041F4A0(memory ? new (memory) FeslUnknown_0041F890 : 0);
}

} // namespace Fesl
