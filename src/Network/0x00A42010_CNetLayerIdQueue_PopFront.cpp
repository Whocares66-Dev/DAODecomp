void __cdecl _invalid_parameter_noinfo();

struct CNetLayerIdNode {
    CNetLayerIdNode* next;
    CNetLayerIdNode* prev;
    unsigned short value;
};

namespace std {
template<class T> struct list {
    struct iterator {
        void* owner;
        void* node;
    };
    iterator* erase(iterator* out, iterator where);
};
}

class CNetLayerIdQueue {
public:
    unsigned short PopFront();
    int unk0;
    CNetLayerIdNode* head;
    unsigned int size;
    unsigned short tag;
};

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
