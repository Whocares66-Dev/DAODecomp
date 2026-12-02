// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"
#include "Fesl/Allocator.h"
#include "Fesl/Debug.h"
#include "Fesl/FeslUnknown_0041CB10.h"
#include "Fesl/FeslUnknown_0041E810.h"
#include "Fesl/FeslUnknown_0041F450.h"
#include "Fesl/FeslUnknown_0041F700.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "Fesl/FeslUnknown_004235B0.h"
#include "Fesl/FeslUnknown_00426A80.h"
#include "Fesl/FeslUnknown_00426DE0.h"
#include "Fesl/FeslUnknown_00427090.h"
#include "Fesl/FeslUnknown_00428460.h"
#include "Fesl/FeslUnknown_00431810.h"
#include "Fesl/FeslUnknown_00431AA0.h"
#include "Fesl/FeslUnknown_00431B50.h"
#include "Fesl/FeslUnknown_00431C80.h"
#include "Fesl/FeslUnknown_00431CB0.h"
#include "Fesl/FeslUnknown_00431D60.h"
#include "Fesl/FeslUnknown_00431E30.h"
#include "Fesl/FeslUnknown_00431E40.h"
#include "Fesl/FeslUnknown_00431E50.h"
#include "Fesl/FeslUnknown_00431EF0.h"
#include "Fesl/FeslUnknown_00442710.h"
#include "Fesl/TitleParameters.h"
#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

using namespace Fesl;

extern Fesl::Allocator *DAT_00C1D9E0;
extern Fesl::Debug *DAT_00C1D9E8;
extern Fesl::TitleParameters *DAT_00C1DA08;
extern Fesl::FeslUnknown_00431810 *DAT_00C1DA20;
extern Fesl::FeslUnknown_0041E860 DAT_00BF1DD4;

Fesl::FeslUnknown_00427090 *FUN_00427400(ServiceHubImpl *hub);           // 0x00427400
Fesl::FeslUnknown_00428460 *FUN_0042B8B0(ServiceHubImpl *hub);           // 0x0042B8B0
Fesl::FeslUnknown_00442710 *FUN_00443550(ServiceHubImpl *hub);           // 0x00443550
void FUN_0042EBD0();                                                     // 0x0042EBD0: idles the FESL services
void FUN_0042F070(Fesl::FeslAriesPacket *packet, const char *direction); // 0x0042F070: logs a packet

__forceinline Fesl::FeslUnknown_0041D1B0::~FeslUnknown_0041D1B0()
{
}

__forceinline Fesl::FeslUnknown_0041F960::FeslUnknown_0041F960()
{
    data = 0;
    length = 0;
    capacity = 0;
    unk24 = 0;
    status = 0;
    unk1C = 0;
    messageType = 0;
    unk28 = 4;
    unk2C = 0;
    last = 0;
    first = 0;
    chunkCount = 0;
    ownsChunks = false;
}

__forceinline Fesl::FeslUnknown_0041F960::~FeslUnknown_0041F960()
{
    FUN_0041F960();
}

// From src/ThirdParty_Fesl/0x00430320_FUN_00430320.cpp
// Creates the hub's account, system and transport services and the
// achievement manager, then the FESL connection.
// FUNCTION: 0x00430320
void FeslUnknown_0041F700::Initialize()
{
    ServiceHubImpl *first = DAT_00C1D9E4;
    first->services[6] = FUN_00427400(DAT_00C1D9E4);
    ServiceHubImpl *hub = DAT_00C1D9E4;
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    void *mem = DAT_00C1D9E0 ? DAT_00C1D9E0->vf07_Allocate(12, 0) : malloc(12);
    DAT_00C1D9E4->services[4] = mem ? new (mem) FeslUnknown_00426DE0(hub) : 0;
    ServiceHubImpl *second = DAT_00C1D9E4;
    second->services[0] = FUN_0042B8B0(DAT_00C1D9E4);
    ServiceHubImpl *third = DAT_00C1D9E4;
    third->managers[5] = FUN_00443550(DAT_00C1D9E4);
    DAT_00C1D9E4->FUN_00430000();
}

// From src/ThirdParty_Fesl/0x00430430_FUN_00430430.cpp
// Starts a transaction and waits for its completion.
// FUNCTION: 0x00430430
void TransactorImpl::FUN_00430430(FeslUnknown_0041F960 *request, FeslUnknown_0041F960 *response, unsigned timeout)
{
    response->FUN_0041FE20();
    if (request->GetStatusValue())
    {
        response->SetStatus(-103);
        return;
    }
    int kind = request->GetUnk28();
    if (kind != unk33C0->GetValue())
    {
        response->SetStatus(-105);
        return;
    }
    if (dispatchDepth)
    {
        response->SetStatus(-109);
        return;
    }
    FeslUnknown_00422640 *entry = FUN_0042FC80();
    entry->response = response;
    FUN_004209F0(entry, timeout);
    transactionTransport->vf04(request, entry->id);
    request->SetUnk24(entry->id);
    response->SetUnk24(entry->id);
    entry->state = 1;
    request->SetFlags(transactionTransport->vf18(request, 1, 0));
    FeslUnknown_0041CB10 *log = FUN_00425C00();
    entry->debugError = log->vf24((int)request, (int)transactionTransport->vf14(DAT_00C1D9E4, request));
    if (!entry->debugError)
    {
        if (FUN_0042FB90(request, "->B"))
        {
            response->SetStatus(-111);
            return;
        }
    }
    else
        ++submittedTransactionCount;
    FeslUnknown_0041E810 &clock = DAT_00BF1DD4;
    FUN_0042EBD0();
    clock.Sleep(10);
    while (DAT_00C1DA20->GetConnectionState())
    {
        if (entry->state == 2 || entry->state == 0)
        {
            FUN_00425060(entry);
            return;
        }
        FUN_0042EBD0();
        clock.Sleep(10);
    }
}

// From src/ThirdParty_Fesl/0x00430D70_FUN_00430D70.cpp
// Processes an incoming FESL transaction and its payload.
// FUNCTION: 0x00430D70
void TransactorImpl::OnPacket(FeslAriesPacket *packet)
{
    const char *payload = packet->payload;
    FeslUnknown_0041F960 data;
    data.FUN_0041F960();
    data.data = const_cast<char *>(payload);
    data.chunkCount = 1;
    data.capacity = packet->size;
    data.unk1C = packet->subtype;
    data.messageType = packet->type;
    data.value.unk04 = packet->fields.unk04;
    data.value.unk08 = packet->fields.unk08;
    data.status = transactionTransport->vf0C(&data);
    int key = transactionTransport->vf08(&data);
    data.unk24 = key;
    if (transactionTransport->vf20(&data))
    {
        if (!FUN_004303C0(&data, key))
            FUN_0042F070(packet, "<-[bad]");
    }
    else if (key && !transactionTransport->vf1C(&data))
    {
        FeslUnknown_00422640 *entry = FUN_00425020(key);
        if (!entry)
        {
            FUN_0042F070(packet, "<-U");
            if (!FUN_00424B90(&data))
                DAT_00C1D9E8->Printf(0, "Error: Unknown inbound txn (tid %d not found).  Dropping txn...\n", key);
        }
        else if (entry->response)
        {
            FUN_0042F070(packet, "<-B");
            entry->response->unk1C = data.unk1C;
            entry->response->messageType = data.messageType;
            entry->response->status = data.status;
            FeslUnknown_0041F960 *block = entry->response;
            if (!block->chunkCount)
                block->FUN_0041FCF0(packet->payload, packet->size);
            else if (block->capacity < (unsigned)packet->size)
            {
                if (block->first)
                    block->FUN_0041FCF0(packet->payload, packet->size);
                else
                    block->status = -100;
            }
            else
            {
                block->length = packet->size;
                memcpy(entry->response->data, packet->payload, packet->size);
            }
            entry->state = 2;
        }
        else
        {
            FUN_0042F070(packet, entry->HasCallback() ? "<-N" : "<-O");
            if (entry->HasCallback())
            {
                ++dispatchDepth;
                entry->Invoke(&data);
                --dispatchDepth;
            }
            else if (entry->HasStatusCallback())
            {
                ++dispatchDepth;
                entry->FUN_00422670(&data);
                --dispatchDepth;
            }
            FUN_00425060(entry);
        }
    }
    else
    {
        FUN_0042F070(packet, "<-A");
        FUN_00424B90(&data);
    }
}

// From src/ThirdParty_Fesl/0x00431870_FUN_00431870.cpp
// FUNCTION: 0x00431870
char *FeslUnknown_00431810::vf27()
{
    FeslUnknown_00431AA0 *owner = dispatcher;
    if (owner != 0)
    {
        return owner->unk134;
    }
    return 0;
}

// From src/ThirdParty_Fesl/0x00431BC0_FUN_00431BC0.cpp
// Whether someone born on the given date is old enough for the country's
// first age limit, by the server's local date.
// FUNCTION: 0x00431BC0
bool FeslUnknown_00431B50::vf08(const char *code, int day, int month, int year)
{
    Entry *item = FindByCode(code);
    if (!item)
        return false;
    int threshold = item->minimumAge;
    FeslDateTime *date = FUN_0041E260()->GetLocalServerTime();
    int years = date->year - year;
    int months = date->month - month;
    if (years < threshold)
        return false;
    return (years != threshold || (months >= 0 && (months != 0 || date->day - day >= 0))) ? true : false;
}

// From src/ThirdParty_Fesl/0x00431C80_FUN_00431C80.cpp
// FUNCTION: 0x00431C80
void FeslUnknown_00431C80::OnActivate(int arg)
{
    static_cast<FeslUnknown_0041F450 *>(DAT_00C1DA08->GetSubobject1D8())->FUN_0041F600();
    dispatcher->FUN_0042C430(3, arg);
}

// From src/ThirdParty_Fesl/0x00431CB0_FUN_00431CB0.cpp
// FUNCTION: 0x00431CB0
void FeslUnknown_00431CB0::OnActivate(int)
{
    static_cast<FeslUnknown_0041F450 *>(DAT_00C1DA08->GetSubobject1D8())->FUN_0041F600();
    dispatcher->FUN_0042C430(4, 0);
}

// From src/ThirdParty_Fesl/0x00431D60_FUN_00431D60.cpp
// FUNCTION: 0x00431D60
void FeslUnknown_00431D60::vf10()
{
    dispatcher->FUN_0042C430(9, 0);
}

// From src/ThirdParty_Fesl/0x00431E30_FUN_00431E30.cpp
// FUNCTION: 0x00431E30
void FeslUnknown_00431E30::FUN_00431E30()
{
    dispatcher->FUN_0042C430(7, 0);
}

// From src/ThirdParty_Fesl/0x00431E40_FUN_00431E40.cpp
// FUNCTION: 0x00431E40
void FeslUnknown_00431E40::vf50()
{
    dispatcher->FUN_0042C430(0xc, 0);
}

// From src/ThirdParty_Fesl/0x00431EA0_FUN_00431EA0.cpp
// FUNCTION: 0x00431EA0
void FeslUnknown_00431E50::vf0C()
{
    if (pending)
    {
        dispatcher->FUN_0042C430(15, 0);
    }
}

// From src/ThirdParty_Fesl/0x00432D80_FUN_00432D80.cpp
// Copies a type-0 activation or clears the record.
// FUNCTION: 0x00432D80
void FeslUnknown_00431EF0::OnActivate(int value)
{
    const Activation *p = reinterpret_cast<const Activation *>(value);
    if (p)
    {
        const Activation *src = (const Activation *)(~((p->type != 0) ? ~0u : 0u) & (unsigned)p);
        activation = *src;
    }
    else
    {
        Activation temp = {0, 0, 0, 0, 0};
        activation = temp;
    }
    active = 1;
}

// From src/ThirdParty_Fesl/0x00433E10_FUN_00433E10.cpp
// Reports a category and message through the dispatcher with no error code.
// FUNCTION: 0x00433E10
void FeslUnknown_00431810::vf24(int category, const char *message)
{
    if (dispatcher)
        dispatcher->FUN_00433B10(0, 0, category, message);
}
