// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR-
#include <intrin.h>
#include <string.h>
#include "DirtySDK/NetConn.h"
#include "ErrorQueue.h"
#include "Fesl/Allocator.h"
#include "Fesl/FeslUnknown_0041CB10.h"
#include "Fesl/FeslUnknown_0041F960.h"
#include "Fesl/FeslUnknown_004235B0.h"
#include "Fesl/FeslUnknown_004311F0.h"
#include "Fesl/FeslUnknown_00431810.h"
#include "Fesl/FeslUnknown_00431AA0.h"
#include "Fesl/FeslUnknown_00431B50.h"
#include "Fesl/FeslUnknown_00431EC0.h"
#include "Fesl/FeslUnknown_00431F00.h"
#include "Fesl/FeslUnknown_00431F70.h"
#include "Fesl/FeslUnknown_00432150.h"
#include "Fesl/FeslUnknown_00432A00.h"
#include "Fesl/FeslUnknown_00435070.h"
#include "Fesl/MemberCallback.h"
#include "ServiceHubImpl.h"
#include "TransactorImpl.h"

// ErrorQueue::FUN_00420FF0 receives the six-word callback by value; ErrorQueue.h spells those words as six
// parameters, which share the by-value layout.
typedef bool (ErrorQueue::*QueueCallback)(int code, Fesl::MemberCallback callback, void *context);

// Starts an outbound transaction or reports an error.
// From src/ThirdParty_Fesl/0x004305B0_FUN_004305B0.cpp
// FUNCTION: 0x004305B0
void TransactorImpl::FUN_004305B0(Fesl::FeslUnknown_0041F960 *request, const Fesl::MemberCallback &callback,
                                  void *context, unsigned timeout)
{
    if (!callback.dispatch && !callback.storage.words[0])
    {
        FUN_00430720(request);
        return;
    }
    QueueCallback queue = reinterpret_cast<QueueCallback>(&ErrorQueue::FUN_00420FF0);
    if (request->GetStatusValue())
    {
        (errors.*queue)(-103, callback, context);
        return;
    }
    int version = request->GetUnk28();
    if (version != unk33C0->GetValue())
    {
        (errors.*queue)(-105, callback, context);
        return;
    }
    Fesl::FeslUnknown_00422640 *transaction = FUN_0042FC80();
    FUN_004209F0(transaction, timeout);
    transaction->callback = callback;
    transaction->context = context;
    transaction->state = 1;
    transactionTransport->vf04(request, transaction->id);
    request->SetUnk24(transaction->id);
    request->SetFlags(transactionTransport->vf18(request, 1, 0));
    transaction->debugError = Fesl::FUN_00425C00()->vf24(
        reinterpret_cast<int>(request), reinterpret_cast<int>(transactionTransport->vf14(DAT_00C1D9E4, request)));
    if (!transaction->debugError ? FUN_0042FB90(request, "->N") : (++submittedTransactionCount, 0))
        (errors.*queue)(-111, callback, context);
}

// From src/ThirdParty_Fesl/0x00430A30_FUN_00430A30.cpp
// FUNCTION: 0x00430A30
int TransactorImpl::FUN_00430A30(Fesl::FeslUnknown_0041F960 *request)
{
    if (request->GetStatusValue())
        return -103;
    Fesl::FeslUnknown_004235B0 *a = unk33C0;
    Fesl::FeslUnknown_0041F960 *r = request;
    int id = r->GetUnk28();
    int actual = a->GetValue();
    if (id != actual)
        return -105;
    transactionTransport->vf04(request, request->GetUnk24());
    request->SetFlags(transactionTransport->vf18(request, 0, 0));
    _ReadWriteBarrier();
    Fesl::FeslUnknown_0041F960 *saved = request;
    (Fesl::FeslUnknown_0041F960 *volatile &)request = 0;
    Fesl::FeslUnknown_0041CB10 *logger = Fesl::FeslUnknown_0041CB10::GetInstance();
    if (!logger->vf24(reinterpret_cast<int>(saved),
                      reinterpret_cast<int>(transactionTransport->vf14(DAT_00C1D9E4, saved))))
        return FUN_0042FB90(saved, "->R");
    ++submittedTransactionCount;
    return (int)request;
}

// From src/ThirdParty_Fesl/0x00431C20_FUN_00431C20.cpp
// FUNCTION: 0x00431C20
bool Fesl::FeslUnknown_00431B50::vf0C(const char *code, int day, int month, int year)
{
    Entry *entry = FindByCode(code);
    if (!entry)
        return false;
    int threshold = entry->minimumAge2;
    FeslDateTime *date = FUN_0041E260()->GetLocalServerTime();
    int years = date->year - year;
    int months = date->month - month;
    if (years < threshold)
        return false;
    return (years != threshold || (months >= 0 && (months != 0 || date->day - day >= 0))) ? true : false;
}

// From src/ThirdParty_Fesl/0x00431DF0_FUN_00431DF0.cpp
// FUNCTION: 0x00431DF0
void Fesl::FeslUnknown_00432A00::OnDeactivate(unsigned nextKey)
{
    FeslUnknown_00435070 *session = static_cast<FeslUnknown_00431AA0 *>(dispatcher)->session;
    if (session->termsOfService != 0)
    {
        Allocator::GetInstance()->vf08_Free(session->termsOfService, 0);
        session->termsOfService = 0;
    }
}

// From src/ThirdParty_Fesl/0x00431EC0_FUN_00431EC0.cpp
// FUNCTION: 0x00431EC0
void Fesl::FeslUnknown_00431EC0::vf18()
{
    dispatcher->FUN_0042C430(4, 0);
}

// From src/ThirdParty_Fesl/0x00431EF0_FUN_00431EF0.cpp
// FUNCTION: 0x00431EF0
void Fesl::FeslUnknown_00431F00::vf14()
{
    dispatcher->FUN_0042C430(1, 0);
}

// From src/ThirdParty_Fesl/0x00431F00_FUN_00431F00.cpp
// FUNCTION: 0x00431F00
void Fesl::FeslUnknown_00431F00::vf18()
{
    dispatcher->FUN_0042C430(2, 0);
}

// The header declares the DirtySDK entry point without the (unused) parameters its callers push.
typedef unsigned(__cdecl *NetConnConnectCall)(int, int, int);

// From src/ThirdParty_Fesl/0x00431F70_FUN_00431F70.cpp
// FUNCTION: 0x00431F70
void Fesl::FeslUnknown_00431F70::OnActivate(int arg)
{
    if (static_cast<FeslUnknown_00431AA0 *>(dispatcher)->unk74 != 5)
        reinterpret_cast<NetConnConnectCall>(DirtySDK::NetConnConnect)(0, 0, 0);
    dispatcher->FUN_0042C430(5, 0);
}

// Invokes the callback with its receiver adjusted by the stored offset.
// From src/ThirdParty_Fesl/0x00431FA0_FUN_00431FA0.cpp
// FUNCTION: 0x00431FA0
void __cdecl Fesl::FUN_00431FA0(MemberCallback *volatile callback, volatile int status, volatile int value)
{
    MemberCallback *data = callback;
    int b = value;
    int a = status;
    data->storage.method(static_cast<char *>(data->receiver) + data->storage.words[1], a, b);
}

// Copies a bounded string, or empties the field when there is none. The constructor selects each destination
// through the null test, as the original did.
static __forceinline void CopyText(char *destination, const char *source, unsigned size)
{
    if (source)
        strncpy(destination, source, size);
    else
        *destination = 0;
}

// From src/ThirdParty_Fesl/0x004320C0_FUN_004320C0.cpp
// FUNCTION: 0x004320C0
Fesl::FeslUnknown_004311F0::FeslUnknown_004311F0(const char *a, const char *b, const char *c, char flag)
{
    type = 2;
    CopyText(a ? text04 : text04, a, sizeof(text04));
    CopyText(b ? text84 : text84, b, sizeof(text84));
    CopyText(c ? textA4 : textA4, c, sizeof(textA4));
    unk4A4 = flag;
}

// From src/ThirdParty_Fesl/0x00432150_FUN_00432150.cpp
// FUNCTION: 0x00432150
Fesl::FeslUnknown_00432150::FeslUnknown_00432150(const char *a, const char *b, const char *c, char flag) : type(3)
{
    data = FeslUnknown_004311F0(a, b, c, flag);
}
