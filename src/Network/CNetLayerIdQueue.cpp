#include "../../include/CNetLayerIdQueue.h"

void __cdecl _invalid_parameter_noinfo();

// FUNCTION: 0x00A41FE0
CNetLayerIdQueue::CNetLayerIdQueue(unsigned short tag)
{
    head = std::list<void*>::_Buynode();
    this->tag = tag;
    size = 0;
}

// FUNCTION: 0x00A42010
unsigned short CNetLayerIdQueue::PopFront()
{
    if (size != 0) {
        CNetLayerIdNode* node = head->next;
        if (node == head) {
            _invalid_parameter_noinfo();
        }
        unsigned short result = node->value;
        std::list<unsigned short>::iterator out;
        std::list<unsigned short>::iterator it;
        it.owner = this;
        it.node = head->next;
        ((std::list<unsigned short>*)this)->erase(&out, it);
        return result;
    }
    return tag;
}
