#pragma once

struct CNetLayerIdNode {
    CNetLayerIdNode* next;
    CNetLayerIdNode* prev;
    unsigned short value;
};

namespace std {
template<class T> struct list {
    static CNetLayerIdNode* _Buynode();
    struct iterator {
        void* owner;
        void* node;
    };
    iterator* erase(iterator* out, iterator where);
};
}

class CNetLayerIdQueue {
public:
    CNetLayerIdQueue(unsigned short tag);
    unsigned short PopFront();
    int unk0;
    CNetLayerIdNode* head;
    unsigned int size;
    unsigned short tag;
};
