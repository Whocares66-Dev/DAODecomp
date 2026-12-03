#include "MessageRegistryRows.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/PostedMessage.h"
#include <deque>
#include "PartyBackpackChangedMessage.h"
#include "MessageRegistry.h"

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
        return rows()[index];
    return s_defaultRow;
}

// FUNCTION: 0x004D7F80
Messages::Private::MessageHandler **__thiscall MessageRegistry::Row::GetSlot(RegistrySlots &slots, unsigned int index)
{
    if (index < slots.size())
        return &slots[index];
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
                    q = &(*row)[bi];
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
    if (receiver->unk4)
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
    while (count != 0)
    {
        unsigned int h = head;
        if (!(h <= count + h))
            _invalid_parameter_noinfo();
        unsigned int idx = h >> 1;
        unsigned int bit = h & 1;
        if (!(h < count + head))
            _invalid_parameter_noinfo();
        if (!(cap > idx))
            idx -= cap;
        Messages::PostedMessage *e = blocks[idx] + bit;
        Messages::Message *target = e->message;
        if (target != 0)
        {
            Messages::MessageReceiver *handler = e->receiver;
            if (handler != 0)
                Messages::Send(target, handler);
        }
        if (count == 0)
            break;

        Messages::PostedMessage *e2 = blocks[head >> 1] + (head & 1);
        Messages::Message *t2 = e2->message;
        if (t2 != 0)
            delete t2;

        head = head + 1;
        if (cap * 2 <= head)
            head = 0;
        count = count - 1;
        if (count == 0)
            head = 0;
    }
}

// FUNCTION: 0x004D8970
void MessageRegistry::FUN_004D8970(int receiver)
{
    std::deque<Messages::PostedMessage> &queue = *reinterpret_cast<std::deque<Messages::PostedMessage> *>(&pad14[0]);
    std::deque<Messages::PostedMessage>::iterator it = queue.begin();
    while (it != queue.end())
    {
        if ((int)it->receiver == receiver)
            it = queue.erase(it);
        else
            ++it;
    }
}

// FUNCTION: 0x004D9170
MessageRegistry::MessageRegistry() : rowVector(0)
{
    nextClassId = 0;
    blocks = 0;
    cap = 0;
    head = 0;
    count = 0;
}

// From src/Messaging/0x004D9190_MessageRegistry_Register.cpp
// FUNCTION: 0x004D9190
void MessageRegistry::Register(unsigned int *classId, unsigned int *slot, unsigned int value)
{
    if (*classId == (unsigned int)-1)
    {
        rows().push_back(RegistrySlots(0));
        *classId = rows().size() - 1;
    }
    AssignClassId((int *)slot);
    RegistrySlots *row = &rows().rowOrDefault(*classId);
    if (Row::first(*row) == 0 || !((unsigned int)*slot < row->size()))
    {
        row->resize(*slot + 1);
    }
    if (Row::slotOrDefault(*row, *slot) == 0)
    {
        Row::slotOrDefault(*row, *slot) = reinterpret_cast<RegistryHandler *>(value);
    }
}

RegistryHandler *MessageRegistry::s_defaultSlot;

MessageRegistry::Row MessageRegistry::s_defaultRow;
