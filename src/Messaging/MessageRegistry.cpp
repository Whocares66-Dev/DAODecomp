#include "PCH/GUIPCH.h"
#include "MessageRegistryRows.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/PostedMessage.h"
#include <deque>
#include "PartyBackpackChangedMessage.h"
#include "MessageRegistry.h"
#include "dao_vc8_intrin.h"

template <> void std::vector<RegistryHandler *>::resize(size_type);

MessageRegistry *g_messageRegistry;

// From src/Messaging/0x004D7F20_MessageRegistry_AssignClassId.cpp
// FUNCTION: 0x004D7F20
void MessageRegistry::AssignClassId(int *classId)
{
    if (*classId == -1)
    {
        *classId = nextClassId;
        nextClassId = nextClassId + 1;
    }
}

// From src/Messaging/0x004D7F40_MessageRegistry_GetRow.cpp

// FUNCTION: 0x004D7F40
MessageRegistry::SlotVectorBase &MessageRegistry::GetRow(unsigned int index)
{
    if (index < rowVector.size())
        return rowVector.ElementAt(index);
    return s_defaultRow;
}

// FUNCTION: 0x004D7F80
Messages::Private::MessageHandler **__thiscall MessageRegistry::Row::GetSlot(RegistrySlots &slots, unsigned int index)
{
    return &Row::slotOrDefault(slots, index);
}

// The deque's push_back (Post 0x004D8C60) constructs its element through std::_Construct, out of line.
// FUNCTION: 0x004D7FB0 std::_Construct<Messages::PostedMessage,Messages::PostedMessage>

// From src/Messaging/0x004D8230_MessageRegistry_HasHandler.cpp

// FUNCTION: 0x004D8230
bool MessageRegistry::HasHandler(Messages::ClassInfo *receiverType, Messages::ClassInfo *messageType)
{
    if (receiverType->id < 0 || messageType->id < 0)
        return false;
    const unsigned int receiverIndex = receiverType->id;
    if (receiverIndex < rowVector.size())
    {
        const RegistrySlots &row = static_cast<const RegistrySlots &>(GetRow(receiverIndex));
        if (Row::first(row) && static_cast<unsigned int>(messageType->id) < row.size() &&
            *Row::GetSlot(static_cast<RegistrySlots &>(GetRow(receiverType->id)), messageType->id))
            return true;
    }
    return false;
}

// From src/Messaging/0x004D82A0_MessageRegistry_Find.cpp
// FUNCTION: 0x004D82A0
RegistryHandler *MessageRegistry::Find(Messages::ClassInfo *receiverType, Messages::ClassInfo *messageType)
{
    for (; messageType; messageType = messageType->parent)
    {
        for (Messages::ClassInfo *receiver = receiverType; receiver; receiver = receiver->parent)
        {
            if (HasHandler(receiver, messageType))
                return Row::slotOrDefault(rowOrDefault(receiver->id), messageType->id);
        }
    }
    return 0;
}

// From src/Messaging/0x004D8330_MessageRegistry_Dispatch.cpp
// FUNCTION: 0x004D8330
bool MessageRegistry::Dispatch(Messages::MessageReceiver *receiver, const Messages::Message *message)
{
    Messages::ClassInfo *receiverType = receiver->GetClassInfo();
    Messages::ClassInfo *messageType = message->GetType();
    if (receiver->enabled)
    {
        RegistryHandler *h = Find(receiverType, messageType);
        if (h != 0)
            return h->Handle(receiver, message);
    }
    return false;
}

// From src/Messaging/0x004D8380_MessageRegistry_DeliverPosted.cpp
// FUNCTION: 0x004D8380
void MessageRegistry::DeliverPosted()
{
    while (!posted.empty())
    {
        Messages::PostedMessage &entry = posted.front();
        Messages::Message *target = entry.message;
        if (target != 0)
        {
            Messages::MessageReceiver *handler = entry.receiver;
            if (handler != 0)
                Messages::Send(target, handler);
        }
        posted.pop_front();
    }
}

// FUNCTION: 0x004D8970
void MessageRegistry::RemovePostedForReceiver(Messages::MessageReceiver *receiver)
{
    std::deque<Messages::PostedMessage>::iterator it = posted.begin();
    while (it != posted.end())
    {
        if (it->receiver == receiver)
            it = posted.erase(it);
        else
            ++it;
    }
}

// FUNCTION: 0x004D8C60
void MessageRegistry::Post(const Messages::PostedMessage &message)
{
    posted.push_back(message);
}

// MessageRegistry's constructor calls the row vector constructor at 0x004D9100.
// FUNCTION: 0x004D9100 ECBase::ECDynArray<ECBase::ECDynArray<Messages::Private::MessageHandler *> >::ECDynArray

// FUNCTION: 0x004D9170
MessageRegistry::MessageRegistry() : rowVector(0), nextClassId(0)
{
}

// From src/Messaging/0x004D9190_MessageRegistry_Register.cpp
// FUNCTION: 0x004D9190
void MessageRegistry::Register(Messages::ClassInfo *receiverClass, Messages::ClassInfo *messageClass,
                               RegistryHandler *handler)
{
    if (receiverClass->id == -1)
    {
        rowVector.push_back(RegistrySlots(0));
        receiverClass->id = rowVector.size() - 1;
    }
    AssignClassId(&messageClass->id);
    RegistrySlots *row = &rowOrDefault(static_cast<unsigned int>(receiverClass->id));
    if (Row::first(*row) == 0 || !(static_cast<unsigned int>(messageClass->id) < row->size()))
    {
        row->resize(static_cast<unsigned int>(messageClass->id) + 1);
    }
    if (Row::slotOrDefault(*row, static_cast<unsigned int>(messageClass->id)) == 0)
    {
        Row::slotOrDefault(*row, static_cast<unsigned int>(messageClass->id)) = handler;
    }
}

RegistryHandler *MessageRegistry::s_defaultSlot;

// FUNCTION: 0x00ACED30 `dynamic initializer for 'MessageRegistry::s_defaultRow''
// FUNCTION: 0x00AD5850 `dynamic atexit destructor for 'MessageRegistry::s_defaultRow''
MessageRegistry::Row MessageRegistry::s_defaultRow;

template <> inline __declspec(noinline) void std::vector<RegistryHandler *>::resize(size_type _Newsize)
{
    resize(_Newsize, value_type());
}
