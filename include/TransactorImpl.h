#pragma once
#include <stddef.h>
#include "ErrorQueue.h"
#include "Fesl/FeslUnknown_0041D440.h"
#include "Fesl/FeslUnknown_0041E290.h"
#include "Fesl/FeslUnknown_00423180.h"
#include "Fesl/FeslUnknown_00426A80.h"
#include "Fesl/IntrusiveList.h"

class ServiceHubImpl;

namespace Fesl
{
// The callback uses the two-word VC8 multiple-inheritance representation.
class __multiple_inheritance FeslUnknown_00437630;
class FeslUnknown_004235B0;
struct FeslUnknown_00422640;
} // namespace Fesl

// The service hub allocates 0x36D0 bytes at 0x00430071.
// 0x0042FA30 installs vftables 0x00AE4848 (+0x00), 0x00AE4834 (+0x04), and 0x00AE482C (+0x08).
class TransactorImpl : public Fesl::FeslUnknown_00423180,
                       public Fesl::FeslAriesConnectionListener,
                       public Fesl::FeslUnknown_0041D440
{
  public:
    virtual ~TransactorImpl(); // 0x0042FB40 (scalar deleting)
    virtual void FUN_00430430(Fesl::FeslUnknown_0041F960 *request, Fesl::FeslUnknown_0041F960 *response,
                              unsigned timeout); // 0x00430430
    virtual void FUN_004305B0(Fesl::FeslUnknown_0041F960 *request, const Fesl::MemberCallback &callback, void *context,
                              unsigned timeout);                                            // 0x004305B0
    virtual int FUN_00430720(Fesl::FeslUnknown_0041F960 *request);                          // 0x00430720
    virtual void FUN_00424EC0(int a, int b, int c, int d);                                  // 0x00424EC0
    virtual int FUN_00430A30(Fesl::FeslUnknown_0041F960 *request);                          // 0x00430A30
    virtual void FUN_00424FC0(Fesl::FeslUnknown_00420780 *key, const int *data, int value); // 0x00424FC0
    virtual void FUN_00424F80(const Fesl::LegacyCommand *command, void(__cdecl *callback)(void *, void *),
                              void *context);                      // 0x00424F80
    virtual void FUN_0042E340(int value);                          // 0x0042E340
    virtual int Nonblock(void *a, int b, void *c, void *d, int e); // 0x00430840

    virtual void OnConnected();                           // 0x00420820 (+4 base)
    virtual void OnClosed();                              // 0x00420850 (+4 base)
    virtual void OnError(int error);                      // 0x00420880 (+4 base)
    virtual void OnPacket(Fesl::FeslAriesPacket *packet); // 0x00430D70 (+4 base)

    virtual void vf04(int now); // 0x0042F4C0 (+8 base)

    typedef void (Fesl::FeslUnknown_00437630::*DefinitionCallback)(Fesl::FeslUnknown_0041F960 *, int);
    void FUN_00433700(Fesl::FeslUnknown_0041F960 *request, Fesl::FeslUnknown_00437630 *receiver,
                      DefinitionCallback method, int flags, int timeout); // 0x00433700

    int FUN_00424F10(const Fesl::FeslUnknown_0041F960 &other); // 0x00424F10
    void FUN_004250D0();                                       // 0x004250D0
    int FUN_00429C00(Fesl::FeslUnknown_0041F960 *input);       // 0x00429C00
    void FUN_0042A010(unsigned now);                           // 0x0042A010
    void FUN_004209F0(Fesl::FeslUnknown_00422640 *transaction, unsigned delay); // 0x004209F0

    unsigned lastIdentifier;                          // +0x0C
    char pad10[0x0C];                                 // +0x10
    unsigned deadline;                                // +0x1C
    unsigned submittedTransactionCount;               // +0x20
    Fesl::FeslUnknown_00426A80 *transport;            // +0x24
    Fesl::FeslUnknown_0041E290 *transactionTransport; // +0x28
    char pad2C[0x3394];                               // +0x2C
    Fesl::FeslUnknown_004235B0 *unk33C0;              // +0x33C0, created by 0x00423620
    Fesl::IntrusiveList list;                         // +0x33C4
    ServiceHubImpl *owner;                            // +0x33D0
    ErrorQueue errors;                                // +0x33D4
};

typedef char TransactorImpl_off_deadline[offsetof(TransactorImpl, deadline) == 0x1C ? 1 : -1];
typedef char TransactorImpl_off_transport[offsetof(TransactorImpl, transport) == 0x24 ? 1 : -1];
typedef char TransactorImpl_off_unk33C0[offsetof(TransactorImpl, unk33C0) == 0x33C0 ? 1 : -1];
typedef char TransactorImpl_off_list[offsetof(TransactorImpl, list) == 0x33C4 ? 1 : -1];
typedef char TransactorImpl_off_errors[offsetof(TransactorImpl, errors) == 0x33D4 ? 1 : -1];
typedef char TransactorImplSize[sizeof(TransactorImpl) == 0x36D0 ? 1 : -1];
