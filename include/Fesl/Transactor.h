#pragma once

namespace Fesl
{

class TxnPacket;
struct MemberCallback;
struct LegacyCommand;

// Abstract interface, vftable 0x00AE1B54.
class Transactor
{
  public:
    Transactor();
    // Inline: only the scalar deleting destructor 0x00423180 and ~TransactorImpl (0x0042EFF0) have its body.
    virtual ~Transactor();
    virtual void SendBlocking(TxnPacket *request, TxnPacket *response, unsigned timeout) = 0;
    virtual void SendWithCallback(TxnPacket *request, const MemberCallback &callback, void *context,
                                  unsigned timeout) = 0;
    virtual int Send(TxnPacket *request) = 0;
    virtual void SendRaw(TxnPacket *request, void(__cdecl *callback)(TxnPacket *, void *), void *context,
                         unsigned timeout) = 0;
    virtual int SendResponse(TxnPacket *request) = 0;
    virtual void RegisterHandler(const LegacyCommand *key, const MemberCallback &callback, void *context) = 0;
    virtual void RegisterCommandHandler(const LegacyCommand *command, void(__cdecl *callback)(TxnPacket *, void *),
                                        void *context) = 0;
    virtual void FUN_0042E340(int value) = 0;
};

} // namespace Fesl
