#pragma once
#include <stddef.h>
#include "Fesl/FeslUnknown_0041E290.h"
#include "Fesl/IntrusiveList.h"

namespace Fesl
{
class FeslUnknown_0041F960;
class FeslUnknown_00420780;
struct MemberCallback;
struct LegacyCommand;
// The callback uses the two-word VC8 multiple-inheritance representation.
class __multiple_inheritance FeslUnknown_00437630;
} // namespace Fesl

// The service hub allocates 0x36D0 bytes at 0x00430071.
// 0x0042FA30 installs the primary vftable at 0x00AE4848.
class TransactorImpl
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

    typedef void (Fesl::FeslUnknown_00437630::*DefinitionCallback)(Fesl::FeslUnknown_0041F960 *, int);
    void FUN_00433700(Fesl::FeslUnknown_0041F960 *request, Fesl::FeslUnknown_00437630 *receiver,
                      DefinitionCallback method, int flags, int timeout); // 0x00433700

    int FUN_00424F10(const Fesl::FeslUnknown_0041F960 &other); // 0x00424F10
    int FUN_00429C00(Fesl::FeslUnknown_0041F960 *input);       // 0x00429C00

    char pad04[0x1C];              // includes the two secondary interface subobjects
    int submittedTransactionCount; // +0x20
    char pad24[0x04];
    Fesl::FeslUnknown_0041E290 *transactionTransport; // +0x28
    char pad2C[0x3394];
    int unk33C0;              // +0x33C0
    Fesl::IntrusiveList list; // +0x33C4
    char pad33D0[0x300];
};

typedef char TransactorImpl_off_unk33C0[offsetof(TransactorImpl, unk33C0) == 0x33C0 ? 1 : -1];
typedef char TransactorImpl_off_list[offsetof(TransactorImpl, list) == 0x33C4 ? 1 : -1];
typedef char TransactorImplSize[sizeof(TransactorImpl) == 0x36D0 ? 1 : -1];
