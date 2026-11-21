#include "../../include/MessageRegistry.h"

extern MessageRegistry* g_messageRegistry;
inline SlotRow* GetRegistryRow(MessageRegistry* registry, unsigned int index) { if (index < registry->rows.size()) return (SlotRow*)&registry->rows[index]; return (SlotRow*)&MessageRegistry::s_defaultRow; }
inline unsigned int& GetSlot(SlotRow* row, unsigned int index) { if (index < row->size()) return (*row)[index]; return *(unsigned int*)&MessageRegistry::s_defaultSlot; }

// From src/Messaging/0x004D7F40_MessageRegistry_GetRow.cpp

// FUNCTION: 0x004D7F40
MessageRow& MessageRegistry::GetRow(unsigned int index)
{

    if (index < rows.size())
        return rows[index];
    return s_defaultRow;
}

// From src/Messaging/0x004740B0_MessageRegistry_Get.cpp
// FUNCTION: 0x004740B0
MessageRegistry* MessageRegistry::Get()
{
    if (g_messageRegistry == 0) {
        g_messageRegistry = new MessageRegistry();
    }
    return g_messageRegistry;
}

// From src/Messaging/0x004D7F20_MessageRegistry_AssignClassId.cpp
// FUNCTION: 0x004D7F20
void MessageRegistry::AssignClassId(int* classId)
{
    if (*classId == -1) {
        *classId = nextClassId;
        nextClassId = nextClassId + 1;
    }
}

// From src/Messaging/0x004D8230_MessageRegistry_HasHandler.cpp

// FUNCTION: 0x004D8230
bool MessageRegistry::HasHandler(int* a, int* b)
{

    if (*a >= 0 && *b >= 0) {

        if ((unsigned int)*a < rows.size()) {

            Row* row = (Row*)&GetRow(*a);

            if (row->slots._Myfirst != 0) {

                if ((unsigned int)*b < row->slots.size()) {

                    unsigned int* slot = ((Row*)&GetRow(*a))->GetSlot(*b);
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
MessageHandler* MessageRegistry::Find(int* a, int* b)
{
    int* p;
    do {
        if (b == 0) {
            return 0;
        }
        for (p = a; p != 0; p = (int*)p[1]) {
            if (HasHandler(p, b)) {
                MessageRow* begin = rows._Myfirst;
                unsigned int idx = (unsigned int)p[0];
                MessageRow* row;
                if (begin == 0 || idx >= rows.size()) {
                    row = &s_defaultRow;
                } else {
                    row = begin + idx;
                }
                unsigned int bi = (unsigned int)b[0];
                MessageHandler** q;
                if (bi < row->slots.size()) {
                    q = &row->slots[bi];
                } else {
                    q = &s_defaultSlot;
                }
                return *q;
            }
        }
        b = (int*)b[1];
    } while (true);
}

// From src/Messaging/0x004D8330_MessageRegistry_Dispatch.cpp
// FUNCTION: 0x004D8330
bool MessageRegistry::Dispatch(Message* a, Message* b)
{
    void* ka = a->GetKey();
    void* kb = b->GetKey();
    if (a->flag) {
        MessageHandler* h = Find((int*)ka, (int*)kb);
        if (h != 0)
            return h->Handle(a, b);
    }
    return false;
}

// From src/Messaging/0x004D8380_MessageRegistry_DeliverPosted.cpp
// FUNCTION: 0x004D8380
void MessageRegistry::DeliverPosted()
{
    while (count != 0) {
        unsigned int h = head;
        if (!(h <= count + h))
            _invalid_parameter_noinfo();
        unsigned int idx = h >> 1;
        unsigned int bit = h & 1;
        if (!(h < count + head))
            _invalid_parameter_noinfo();
        if (!(cap > idx))
            idx -= cap;
        PostedEntry* e = blocks[idx] + bit;
        Message* target = e->target;
        if (target != 0) {
            void* handler = e->handler;
            if (handler != 0)
                Messages::Send(target, handler);
        }
        if (count == 0)
            break;

        PostedEntry* e2 = blocks[head >> 1] + (head & 1);
        Message* t2 = e2->target;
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

// From src/Messaging/0x004D9190_MessageRegistry_Register.cpp
// FUNCTION: 0x004D9190
void MessageRegistry::Register(unsigned int* classId, unsigned int* slot, unsigned int value)
{
    if (*classId == (unsigned int)-1) {
        rows.push_back(std::vector<void*>(0));
        *classId = rows.size() - 1;
    }
    AssignClassId((int*)slot);
    SlotRow* row = GetRegistryRow(this, *classId);
    if (row->_Myfirst == 0 || !((unsigned int)*slot < row->size())) {
        row->resize(*slot + 1);
    }
    if (GetSlot(row, *slot) == 0) {
        GetSlot(row, *slot) = value;
    }
}

