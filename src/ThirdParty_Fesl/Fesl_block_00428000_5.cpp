// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
#include <intrin.h>
#include <new>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Fesl/Allocator.h"
#include "Fesl/Debug.h"
#include "Fesl/FeslUnknown_0041D1C0.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "Fesl/FeslUnknown_00422640.h"
#include "Fesl/FeslUnknown_00428B40.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"

extern Fesl::Allocator *DAT_00C1D9E0;
extern Fesl::Debug *DAT_00C1D9E8;

__forceinline Fesl::FeslUnknown_0041D1B0::~FeslUnknown_0041D1B0()
{
}

__forceinline Fesl::FeslUnknown_0041F960::~FeslUnknown_0041F960()
{
    FUN_0041F960();
}

__forceinline Fesl::FeslUnknown_00428B40::FeslUnknown_00428B40(::ServiceHubImpl *hub) : FeslUnknown_00421660(hub)
{
    FUN_004238B0();
}

struct Part
{
    int a, b, c, d, e, f;
    __forceinline void init()
    {
        a = 0;
        b = 0;
        memset(&c, 0, 16);
    }
};
struct Record
{
    int first, early;
    char flag;
    char pad[15];
    Part p, q;
    int last;
};
struct FUN_0042A0F0
{
    int unk00;
    Record records[10];
    FUN_0042A0F0();
};
// Initializes ten records and sets the initial index to -1.

namespace Fesl
{

class FeslUnknown_0041CC30
{
  public:
    virtual ~FeslUnknown_0041CC30()
    {
    }
};

class FeslUnknown_00429AF0 : public FeslUnknown_0041CC30
{
  public:
    FeslUnknown_00429AF0();
    void FUN_0041F450();
    virtual ~FeslUnknown_00429AF0()
    {
        FUN_0041F450();
    }
};
} // namespace Fesl

// Runs each deferred call that has a callback, then empties the list.
// FUNCTION: 0x00428900
void ServiceHubImpl::FUN_00428900()
{
    DeferredCall *end = unk104.end();
    for (DeferredCall *p = unk104.begin(); p != end; ++p)
    {
        if (p->callback)
        {
            p->data = p->payload;
            p->callback(p);
        }
    }
    unk104.clear();
}

// Builds a lobby list request and writes its filters and favorites.
// FUNCTION: 0x00428D60
void Fesl::FeslUnknown_00428B40::FUN_00428D60(FeslUnknown_0041F960 *out, char fav, char full, char priv, char closed,
                                              unsigned size, FeslUnknown_0041D1C0 *attrs, const char *player,
                                              const char *game, const char *playerUid, const char *gameUid)
{
    out->FUN_0041FE20();
    out->SetMessageType(0x4c4c5354);
    out->SetUnk28(3);
    out->FUN_00424580("FILTER-FAV-ONLY", fav != 0);
    out->FUN_00424580("FILTER-NOT-FULL", full != 0);
    out->FUN_00424580("FILTER-NOT-PRIVATE", priv != 0);
    out->FUN_00424580("FILTER-NOT-CLOSED", closed != 0);
    out->FUN_00424580("FILTER-MIN-SIZE", size);
    if (attrs)
        attrs->vf58(out, "FILTER-ATTR-U-", "");
    out->FUN_00424690("FAV-PLAYER", player);
    out->FUN_00424690("FAV-GAME", game);
    out->FUN_00424690("FAV-PLAYER-UID", playerUid);
    out->FUN_00424690("FAV-GAME-UID", gameUid);
}

// Creates the lobby service for the shared hub.
// FUNCTION: 0x004297C0
Fesl::FeslUnknown_00428B40 *FUN_004297C0(ServiceHubImpl *hub)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    void *memory = DAT_00C1D9E0 ? DAT_00C1D9E0->vf07_Allocate(sizeof(Fesl::FeslUnknown_00428B40), 0)
                                : malloc(sizeof(Fesl::FeslUnknown_00428B40));
    return memory ? new (memory) Fesl::FeslUnknown_00428B40(hub) : 0;
}

// From src/ThirdParty_Fesl/0x00429AF0_FUN_00429AF0.cpp
// Scalar deleting destructor of FeslUnknown_00429AF0 (vftable 0x00AE35FC, base
// 0x00AE1944).
// FUNCTION: 0x00429AF0 Fesl::FeslUnknown_00429AF0::`scalar deleting destructor'
namespace Fesl
{
FeslUnknown_00429AF0::FeslUnknown_00429AF0()
{
}

} // namespace Fesl

// Handles a request timeout and dispatches its callback if present.
// FUNCTION: 0x00429F00
void TransactorImpl::FUN_00429F00(Fesl::FeslUnknown_00422640 *transaction, int status)
{
    if (transaction)
    {
        if (transaction->response)
        {
            DAT_00C1D9E8->Printf(0, "TID %i --- timeout of Block request\n", transaction->id);
            transaction->response->SetStatus(status);
            transaction->state = 2;
            return;
        }
        if (transaction->callback.dispatch ? 1 : (int)transaction->callback.storage.words[0])
        {
            {
                unsigned char buffer[0x100];
                Fesl::FeslUnknown_0041F960 fields(buffer, 0x100);
                DAT_00C1D9E8->Printf(0, "TID %i --- timeout of Nonblock request\n", transaction->id);
                transactionTransport->vf04(&fields, transaction->id);
                fields.SetStatus(status);
                transaction->Invoke(&fields);
            }
            FUN_00425060(transaction);
            return;
        }
        DAT_00C1D9E8->Printf(0, "TID %i --- ignored timeout\n", transaction->id);
        FUN_00425060(transaction);
    }
}

// From src/ThirdParty_Fesl/0x0042A0F0_FUN_0042A0F0.cpp
// FUNCTION: 0x0042A0F0
FUN_0042A0F0::FUN_0042A0F0()
{
    Record *r = records;
    int count = 9;
    do
    {
        r->p.init();
        r->q.init();
        r->first = 0;
        r->flag = 0;
        r->early = 0;
        r->last = 0;
        ++r;
        --count;
    } while (count >= 0);
    unk00 = -1;
}
