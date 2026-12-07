#include "PCH/GUIPCH.h"
#include "MessageRegistryRows.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/PostedMessage.h"
#include <deque>
#include "PartyBackpackChangedMessage.h"
#include "MessageRegistry.h"
#include <intrin.h>
#pragma intrinsic(_WriteBarrier)

template <> void std::vector<RegistryHandler *>::resize(size_type);
template <> std::vector<std::vector<RegistryHandler *> >::vector(size_type);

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

    if (index < rows().size())
        return static_cast<std::vector<RegistrySlots> &>(rows())[index];
    return s_defaultRow;
}

// FUNCTION: 0x004D7F80
Messages::Private::MessageHandler **__thiscall MessageRegistry::Row::GetSlot(RegistrySlots &slots, unsigned int index)
{
    if (index < slots.size())
        return &static_cast<std::vector<RegistryHandler *> &>(slots)[index];
    return &MessageRegistry::s_defaultSlot;
}

// FUNCTION: 0x004D7FB0
void Messages::PostedMessage::CopyPostedMessage(Messages::PostedMessage *volatile dst,
                                                const Messages::PostedMessage *src)
{
    new (dst) Messages::PostedMessage(*src);
}

// From src/Messaging/0x004D8230_MessageRegistry_HasHandler.cpp

// FUNCTION: 0x004D8230
bool MessageRegistry::HasHandler(Messages::ClassInfo *a, Messages::ClassInfo *b)
{

    if (a->id >= 0 && b->id >= 0)
    {

        if ((unsigned int)a->id < rows().size())
        {

            RegistrySlots *row = &static_cast<RegistrySlots &>(GetRow(a->id));

            if (Row::first(*row) != 0)
            {

                if ((unsigned int)b->id < row->size())
                {

                    RegistryHandler **slot = Row::GetSlot(static_cast<RegistrySlots &>(GetRow(a->id)), b->id);
                    if (*slot != 0)
                        return true;
                }
            }
        }
    }
    return false;
}

// From src/Messaging/0x004D82A0_MessageRegistry_Find.cpp
// FUNCTION: 0x004D82A0
RegistryHandler *MessageRegistry::Find(Messages::ClassInfo *a, Messages::ClassInfo *b)
{
    Messages::ClassInfo *p;
    do
    {
        if (b == 0)
        {
            return 0;
        }
        for (p = a; p != 0; p = static_cast<Messages::ClassInfo *>(p->parent))
        {
            if (HasHandler(p, b))
            {
                RegistrySlots *begin = rows().first();
                unsigned int idx = (unsigned int)p->id;
                RegistrySlots *row;
                if (begin == 0 || idx >= rows().size())
                {
                    row = &s_defaultRow;
                }
                else
                {
                    row = begin + idx;
                }
                unsigned int bi = (unsigned int)b->id;
                RegistryHandler **q;
                if (bi < row->size())
                {
                    q = &row->ElementAt(bi);
                }
                else
                {
                    q = &s_defaultSlot;
                }
                return *q;
            }
        }
        b = static_cast<Messages::ClassInfo *>(b->parent);
    } while (true);
}

// From src/Messaging/0x004D8330_MessageRegistry_Dispatch.cpp
// FUNCTION: 0x004D8330
bool MessageRegistry::Dispatch(Messages::MessageReceiver *receiver, Messages::Message *message)
{
    Messages::ClassInfo *receiverType = receiver->GetClassInfo();
    Messages::ClassInfo *messageType = static_cast<Messages::ClassInfo *>(message->GetType());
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
// FUNCTION: 0x004D9100 std::vector<std::vector<Messages::Private::MessageHandler *>>::vector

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
        rows().push_back(RegistrySlots(0));
        receiverClass->id = rows().size() - 1;
    }
    AssignClassId(&messageClass->id);
    RegistrySlots *row = &rows().rowOrDefault(static_cast<unsigned int>(receiverClass->id));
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

template <> __forceinline std::vector<RegistrySlots>::vector(const allocator_type &_Al) : _Mybase(_Al)
{
    _WriteBarrier();
    _Myfirst = 0;
    _Mylast = 0;
    _Myend = 0;
}

namespace
{
struct RowVectorTag
{
};

struct RowVectorInit : std::vector<RegistrySlots>
{
    static void *operator new(size_t, void *p, RowVectorTag *)
    {
        return p;
    }
    __forceinline explicit RowVectorInit(unsigned int count) : std::vector<RegistrySlots>(allocator_type())
    {
        if (count > 0)
        {
            resize(count, RegistrySlots(0));
        }
    }
};
} // namespace

template <> inline __declspec(noinline) std::vector<std::vector<RegistryHandler *> >::vector(size_type _Count)
{
    __assume(this != 0);
    new (this, static_cast<RowVectorTag *>(0)) RowVectorInit(_Count);
}
