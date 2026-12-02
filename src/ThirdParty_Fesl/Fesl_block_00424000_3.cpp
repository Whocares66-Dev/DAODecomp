// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
#include "DirtySDK/TagField.h"
#include "Fesl/Debug.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "Fesl/FeslUnknown_00422640.h"
#include "Fesl/LegacyCommand.h"
#include "Fesl/MemberCallback.h"
#include "TransactorImpl.h"

extern Fesl::Debug *DAT_00C1D9E8;
extern const char *DAT_00BF148C;
extern const char *DAT_00BF1490;
extern const char *DAT_00BF1494;

__forceinline Fesl::FeslUnknown_0041D1B0::~FeslUnknown_0041D1B0()
{
}

__forceinline Fesl::FeslUnknown_0041F960::~FeslUnknown_0041F960()
{
    FUN_0041F960();
}

// Registers a plain callback for a legacy command through virtual slot 6.
// FUNCTION: 0x00424F80
void TransactorImpl::FUN_00424F80(const Fesl::LegacyCommand *command, void(__cdecl *callback)(void *, void *),
                                  void *context)
{
    Fesl::MemberCallback descriptor(reinterpret_cast<Fesl::MemberCallback::PlainCallback>(callback));
    FUN_00424FC0(reinterpret_cast<Fesl::FeslUnknown_00420780 *>(const_cast<Fesl::LegacyCommand *>(command)),
                 reinterpret_cast<const int *>(&descriptor), reinterpret_cast<int>(context));
}

// Processes debug error overrides for pending transactions.
// FUNCTION: 0x004250D0
void TransactorImpl::FUN_004250D0()
{
    unsigned n = transactions.size();
    for (unsigned i = 0; i < n; ++i)
    {
        if (submittedTransactionCount <= 0)
            break;
        Fesl::FeslUnknown_00422640 *p = &transactions[i];
        if (p->state && p->debugError && p->debugError != -102)
        {
            --submittedTransactionCount;
            if (p->response)
            {
                DAT_00C1D9E8->Printf(0, "TID %i --- returning debug error override, err=%i\n", p->id, p->debugError);
                p->response->SetStatus(p->debugError);
                p->state = 2;
                return;
            }
            if (p->callback.dispatch ? 1 : (int)p->callback.storage.words[0])
            {
                unsigned char buffer[256];
                Fesl::FeslUnknown_0041F960 fields(buffer, 256);
                DAT_00C1D9E8->Printf(0, "TID %i --- returning debug error override, err=%i\n", p->id, p->debugError);
                transactionTransport->vf04(&fields, p->id);
                fields.SetStatus(p->debugError);
                p->Invoke(&fields);
            }
            else
            {
                DAT_00C1D9E8->Printf(0, "TID %i --- ignoring debug error override, err=%i\n", p->id, p->debugError);
            }
            FUN_00425060(p);
        }
    }
}

// FUNCTION: 0x00425450
unsigned __stdcall FUN_00425450(const Fesl::FeslUnknown_0041F960 *packet)
{
    return packet->GetFlags() >> 29 & 1;
}

// FUNCTION: 0x00425460
int __stdcall FUN_00425460(Fesl::FeslUnknown_0041F960 *packet)
{
    unsigned char *value = packet->FUN_0041FC40(DAT_00BF148C);
    if (value != 0)
        return DirtySDK::TagFieldGetNumber((const char *)value, 0);
    return 0;
}

// FUNCTION: 0x004254C0
void __stdcall FUN_004254C0(Fesl::FeslUnknown_0041F960 *packet, int value)
{
    packet->FUN_00424580(DAT_00BF1490, value);
}

// FUNCTION: 0x004254E0
void __stdcall FUN_004254E0(Fesl::FeslUnknown_0041F960 *packet, int value)
{
    packet->FUN_00424580(DAT_00BF1494, value);
}

const char *DAT_00BF148C = "decodedSize";
const char *DAT_00BF1490 = "TID";
const char *DAT_00BF1494 = "TID";
