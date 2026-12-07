#pragma once
#include <stddef.h>
#include <EASTL/fixed_vector.h>
#include "ErrorQueue.h"
#include "Fesl/ContainerAllocator.h"
#include "Fesl/FeslUnknown_0041D440.h"
#include "Fesl/TransactionTransport.h"
#include "Fesl/FeslUnknown_00420960.h"
#include "Fesl/PendingTransaction.h"
#include "Fesl/Transactor.h"
#include "Fesl/AriesConnection.h"
#include "Fesl/IntrusiveList.h"
#include "Fesl/MemberCallback.h"

class ServiceHubImpl;

namespace Fesl
{
// The callback uses the two-word VC8 multiple-inheritance representation.
class __multiple_inheritance AchievementManagerImpl;
class ConnectionStateNotifier;
struct PendingTransaction;
} // namespace Fesl

// The service hub allocates 0x36D0 bytes at 0x00430071.
// 0x0042FA30 installs vftables 0x00AE4848 (+0x00), 0x00AE4834 (+0x04), and 0x00AE482C (+0x08).
class TransactorImpl : public Fesl::Transactor, public Fesl::FeslAriesConnectionListener, public Fesl::IdleListener
{
  public:
    explicit TransactorImpl(ServiceHubImpl *hub); // 0x0042FA30
    virtual ~TransactorImpl();                    // 0x0042FB40 (scalar deleting)
    virtual void FUN_00430430(Fesl::TxnPacket *request, Fesl::TxnPacket *response,
                              unsigned timeout); // 0x00430430
    virtual void SendWithCallback(Fesl::TxnPacket *request, const Fesl::MemberCallback &callback, void *context,
                                  unsigned timeout); // 0x004305B0
    virtual int Send(Fesl::TxnPacket *request);      // 0x00430720
    virtual void SendRaw(Fesl::TxnPacket *request, void(__cdecl *callback)(void *, FeslHandler *), void *context,
                         unsigned timeout);                                          // 0x00424EC0
    virtual int SendResponse(Fesl::TxnPacket *request);                              // 0x00430A30
    virtual void RegisterHandler(Fesl::HandlerKey *key, const int *data, int value); // 0x00424FC0
    virtual void RegisterCommandHandler(const Fesl::LegacyCommand *command, void(__cdecl *callback)(void *, void *),
                                        void *context); // 0x00424F80
    virtual void FUN_0042E340(int value);               // 0x0042E340
    virtual void Nonblock(Fesl::TxnPacket *request, const Fesl::MemberCallback *callback, const void *payload,
                          unsigned size, int timeout); // 0x00430840

    virtual void OnConnected();                           // 0x00420820 (+4 base)
    virtual void OnClosed();                              // 0x00420850 (+4 base)
    virtual void OnError(int error);                      // 0x00420880 (+4 base)
    virtual void OnPacket(Fesl::FeslAriesPacket *packet); // 0x00430D70 (+4 base)

    virtual void Idle(int now); // 0x0042F4C0 (+8 base)

    typedef void (Fesl::AchievementManagerImpl::*DefinitionCallback)(Fesl::TxnPacket *, int);
    void SendRequest(Fesl::TxnPacket *request, Fesl::AchievementManagerImpl *receiver, DefinitionCallback method,
                     int flags, int timeout); // 0x00433700
    // The same 0x00433700 body serves every receiver type (identical instantiations).
    template <class Receiver>
    __declspec(noinline) void SendRequest(Fesl::TxnPacket *request, Receiver *receiver,
                                          void (Receiver::*method)(Fesl::TxnPacket *, int), int flags,
                                          int timeout) // 0x00433700
    {
        SendWithCallback(request, Fesl::MemberCallback(receiver, method), reinterpret_cast<void *>(flags), timeout);
    }
    // ErrorQueue::FUN_00420FF0 receives the six-word callback by value; ErrorQueue.h spells those words as six
    // parameters, which share the by-value layout.
    typedef bool (ErrorQueue::*QueueStatus)(int code, Fesl::MemberCallback callback, unsigned context);

    // Queues an error status for a receiver's response method (0x00438420); one body serves every receiver type.
    template <class Receiver>
    __declspec(noinline) void QueueMemberError(int status, Receiver *receiver,
                                               void (Receiver::*method)(Fesl::TxnPacket *, int), unsigned context)
    {
        void (Receiver::*bound)(Fesl::TxnPacket *, int) = method;
        QueueStatus queue = reinterpret_cast<QueueStatus>(&ErrorQueue::FUN_00420FF0);
        (errors.*queue)(status, Fesl::MemberCallback(FUN_00437B40, receiver, &bound, sizeof(bound)), context);
    }
    // Sends a request whose reply goes to a receiver's response method (0x00438470); one body serves every receiver.
    template <class Receiver>
    void SendToMember(Fesl::TxnPacket *request, Receiver *receiver, void (Receiver::*method)(Fesl::TxnPacket *, int),
                      void *context, unsigned timeout)
    {
        void (Receiver::*bound)(Fesl::TxnPacket *, int) = method;
        Fesl::MemberCallback callback(FUN_00437B40, receiver, &bound, sizeof(bound));
        SendWithCallback(request, callback, context, timeout);
    }

    // A registered handler: 32 slots at +0x2E40 (0x2C bytes each); 0x00424FC0 fills one.
    struct Slot
    {
        // The inline construction in 0x0042FA30.
        __forceinline Slot() : used(false)
        {
            key.name = "";
            key.qualifier = 0;
            key.id = 0;
            context = 0;
            callback.Reset();
        }

        bool used;                     // +0x00
        Fesl::HandlerKey key;          // +0x04
        Fesl::MemberCallback callback; // +0x10
        int context;                   // +0x28
    };

    Slot *FUN_00420960();                                                 // 0x00420960
    Slot *FUN_004209A0(Fesl::HandlerKey *key);                            // 0x004209A0
    Slot *FUN_00424A80(const char *name);                                 // 0x00424A80
    bool FUN_00424B90(Fesl::TxnPacket *fields);                           // 0x00424B90
    Fesl::PendingTransaction *FUN_00425020(int id);                       // 0x00425020
    void FUN_00425060(Fesl::PendingTransaction *transaction);             // 0x00425060
    void FUN_00429F00(Fesl::PendingTransaction *transaction, int status); // 0x00429F00
    // 0x0042E390: times out (-104) every pending transaction whose callback receiver is owner.
    void CancelByOwner(const char *owner);
    int FUN_00424F10(const Fesl::TxnPacket &other);                           // 0x00424F10
    void FUN_004250D0();                                                      // 0x004250D0
    int FUN_00429C00(Fesl::TxnPacket *input);                                 // 0x00429C00
    void FUN_0042A010(unsigned now);                                          // 0x0042A010
    void FUN_004209F0(Fesl::PendingTransaction *transaction, unsigned delay); // 0x004209F0
    Fesl::PendingTransaction *FUN_0042FC80(); // 0x0042FC80: a free transaction with a new id
    bool FUN_00424CE0(Fesl::TxnPacket *packet, Fesl::PendingTransaction *transaction); // 0x00424CE0
    int FUN_0042FB90(Fesl::TxnPacket *request, const char *direction);                 // 0x0042FB90: send failed
    // 0x004303C0: an unsolicited reply for id (or the active transaction, or a new one).
    bool FUN_004303C0(Fesl::TxnPacket *packet, int id);

    // The scalar deleting destructor 0x0042FB40 frees through the FESL allocator.
    static __forceinline void operator delete(void *p)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0)
            DAT_00C1D9E0->vf08_Free(p, 0);
        else
            free(p);
    }

    unsigned lastIdentifier;                          // +0x0C
    int activeTransaction;                            // +0x10 (cleared by 0x00425060)
    int slotCount;                                    // +0x14 (slots in use, 0x00420960)
    int dispatchDepth;                                // +0x18 (0x00424B90)
    unsigned deadline;                                // +0x1C
    unsigned submittedTransactionCount;               // +0x20
    Fesl::AriesConnection *transport;                 // +0x24
    Fesl::TransactionTransport *transactionTransport; // +0x28
    // The pending transactions: 128 records inline, overflowing to the FESL allocator. Its destructor (0x0042ED10),
    // DoDestroyValues (0x0042E7F0) and DoInsertValue (0x0042EE30) are out of line.
    typedef eastl::fixed_vector<Fesl::PendingTransaction, 128, true, Fesl::ContainerAllocator> Transactions;
    Transactions transactions;                    // +0x2C
    Slot slots[32];                               // +0x2E40
    Fesl::ConnectionStateNotifier *stateNotifier; // +0x33C0, created by 0x00423620
    Fesl::IntrusiveList list;                     // +0x33C4
    ServiceHubImpl *owner;                        // +0x33D0
    ErrorQueue errors;                            // +0x33D4
};

typedef char TransactorImpl_off_deadline[offsetof(TransactorImpl, deadline) == 0x1C ? 1 : -1];
typedef char TransactorImpl_off_transactions[offsetof(TransactorImpl, transactions) == 0x2C ? 1 : -1];
typedef char TransactorImpl_off_transport[offsetof(TransactorImpl, transport) == 0x24 ? 1 : -1];
typedef char TransactorImpl_Slot_size[sizeof(TransactorImpl::Slot) == 0x2C ? 1 : -1];
typedef char TransactorImpl_off_slots[offsetof(TransactorImpl, slots) == 0x2E40 ? 1 : -1];
typedef char TransactorImpl_off_stateNotifier[offsetof(TransactorImpl, stateNotifier) == 0x33C0 ? 1 : -1];
typedef char TransactorImpl_off_list[offsetof(TransactorImpl, list) == 0x33C4 ? 1 : -1];
typedef char TransactorImpl_off_errors[offsetof(TransactorImpl, errors) == 0x33D4 ? 1 : -1];
typedef char TransactorImplSize[sizeof(TransactorImpl) == 0x36D0 ? 1 : -1];
