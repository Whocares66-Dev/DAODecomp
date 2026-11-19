namespace std {
template<class T> struct vector {
    void* storage[4];
    vector() {}
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
};
struct wstring {
    wchar_t* ptr;
    int len;
    int cap;
    ~wstring();
};
}

class LocString {
public:
    LocString();
    ~LocString();
    int pad[10];
};

struct KeyHead {
    int index;
    int group;
    KeyHead() { index = 0; group = 0; }
};
struct KeyTail {
    int slot;
    int set;
    int field10;
    int field14;
    KeyTail() { slot = 0xff; set = -1; field10 = -1; field14 = -1; }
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
    std::vector<void*> displaced;
    unsigned char itemChanged;
    int count;
    LocString message;
    ItemMove();
    ~ItemMove();
};

// FUNCTION: 0x007617F0
ItemMove::ItemMove() : success(0), item(0), displaced(0), itemChanged(0), count(0) {}
