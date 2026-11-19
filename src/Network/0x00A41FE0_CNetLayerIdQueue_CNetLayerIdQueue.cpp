// Candidate for 0x00A41FE0 CNetLayerIdQueue::CNetLayerIdQueue.

namespace std {
template<class T> struct list {
    static void* _Buynode();
};
}

class CNetLayerIdQueue {
public:
    CNetLayerIdQueue(unsigned short tag);
    int unk0;
    void* head;
    unsigned int size;
    unsigned short tag;
};

// FUNCTION: 0x00A41FE0
CNetLayerIdQueue::CNetLayerIdQueue(unsigned short tag)
{
    head = std::list<void*>::_Buynode();
    this->tag = tag;
    size = 0;
}
