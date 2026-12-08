#pragma once

#include <vector>
#include <deque>
#include "ECBase/ECDynArray.h"
#include "Messages/PostedMessage.h"

namespace Messages
{
struct ClassInfo;
class Message;
class MessageReceiver;
struct PostedMessage;
namespace Private
{
class MessageHandler;
}
bool Send(const Message *message, MessageReceiver *receiver);
} // namespace Messages

class MessageRegistry
{
    typedef Messages::Private::MessageHandler RegistryHandler;
    typedef std::_Vector_val<RegistryHandler *, std::allocator<RegistryHandler *> > SlotVectorBase;

  public:
    class Row;

  private:
    // One slot array per message class id.
    ECBase::ECDynArray<ECBase::ECDynArray<RegistryHandler *> > rowVector;
    ECBase::ECDynArray<RegistryHandler *> &rowOrDefault(unsigned int index);
    MessageRegistry(const MessageRegistry &);
    MessageRegistry &operator=(const MessageRegistry &);

  public:
    int nextClassId;
    std::deque<Messages::PostedMessage> posted; // +0x14: messages queued by Messages::Post, delivered by DeliverPosted

    static Row s_defaultRow;
    static RegistryHandler *s_defaultSlot;
    MessageRegistry();
    ~MessageRegistry();
    static MessageRegistry *Get();
    void AssignClassId(int *classId);
    void RemovePostedForReceiver(
        Messages::MessageReceiver *receiver); // 0x004D8970: drops the receiver's posted messages

    // Preserve the out-of-line call in HasHandler.
    inline __declspec(noinline) SlotVectorBase &GetRow(unsigned int index);
    bool HasHandler(Messages::ClassInfo *a, Messages::ClassInfo *b);
    RegistryHandler *Find(Messages::ClassInfo *a, Messages::ClassInfo *b);
    bool Dispatch(Messages::MessageReceiver *receiver, const Messages::Message *message);
    void Post(const Messages::PostedMessage &message); // 0x004D8C60: appends to posted deque
    void DeliverPosted();
    void Register(Messages::ClassInfo *receiverClass, Messages::ClassInfo *messageClass, RegistryHandler *handler);

    // Registers `Handler` of receiver class `Receiver` for `MessageType` (defined in
    // Messages/Private/MemberFunctionMessageHandler.h).
    template <class Receiver, class MessageType, bool (Receiver::*Handler)(const MessageType &)> void RegisterHandler();
};
