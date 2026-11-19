#include <LocString.h>
namespace std {
template<class T> struct vector {
    void* storage[4];
    vector(const vector& other);
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
};
}

struct KeyHead {
    int index;
    int group;
};
struct KeyTail {
    int slot;
    int set;
    int field10;
    int field14;
};
struct ItemLocationKey {
    KeyHead head;
    KeyTail tail;
};

class CCItem;


class ItemMove {
public:
    unsigned char success;
    ItemLocationKey key;
    CCItem* item;
    std::vector<unsigned int> displaced;
    unsigned char itemChanged;
    int count;
    LocString message;
    ItemMove(const ItemMove& other);
};

// FUNCTION: 0x006B23B0
ItemMove::ItemMove(const ItemMove& other)
    : success(other.success), key(other.key), item(other.item), displaced(other.displaced),
      itemChanged(other.itemChanged), count(other.count), message(other.message) {
}
