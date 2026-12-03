#pragma once

namespace Fesl
{

class TxnPacket;
struct FeslUnknown_00420780;
struct MemberCallback;
struct LegacyCommand;

// Abstract interface, vftable 0x00AE1B54.
class Transactor
{
  public:
    // Inline: only the scalar deleting destructor 0x00423180 and ~TransactorImpl (0x0042EFF0) have its body.
    virtual ~Transactor()
    {
    }
    virtual void FUN_00430430(TxnPacket *request, TxnPacket *response, unsigned timeout) = 0;
    virtual void FUN_004305B0(TxnPacket *request, const MemberCallback &callback, void *context,
                              unsigned timeout) = 0;
    virtual int FUN_00430720(TxnPacket *request) = 0;
    virtual void FUN_00424EC0(int a, int b, int c, int d) = 0;
    virtual int FUN_00430A30(TxnPacket *request) = 0;
    virtual void FUN_00424FC0(FeslUnknown_00420780 *key, const int *data, int value) = 0;
    virtual void FUN_00424F80(const LegacyCommand *command, void(__cdecl *callback)(void *, void *), void *context) = 0;
    virtual void FUN_0042E340(int value) = 0;
};

} // namespace Fesl
