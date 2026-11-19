namespace std {
struct wstring {
    wchar_t* ptr;
    int len;
    int cap;
    int pad[4];
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

namespace ECBase {
template<class T> struct ECDynArray {
    void* storage[4];
    void* operator=(void* other);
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

struct LocString {
    unsigned char resolved;
    unsigned stringId;
    std::wstring text;
    unsigned char tlkFlag;
    unsigned char hasText;
    unsigned char isLiteral;
};

class ItemMove {
public:
    unsigned char success;
    ItemLocationKey key;
    CCItem* item;
    ECBase::ECDynArray<void*> displaced;
    unsigned char itemChanged;
    int count;
    LocString message;
    void* operator=(void* other);
};

// FUNCTION: 0x006B2320
void* ItemMove::operator=(void* other) {
    ItemMove* s = (ItemMove*)other;
    success = s->success;
    key.head.index = s->key.head.index;
    key.head.group = s->key.head.group;
    key.tail.slot = s->key.tail.slot;
    key.tail.set = s->key.tail.set;
    key.tail.field10 = s->key.tail.field10;
    key.tail.field14 = s->key.tail.field14;
    item = s->item;
    displaced.operator=((char*)other + 0x20);
    itemChanged = s->itemChanged;
    count = s->count;
    message.resolved = s->message.resolved;
    message.stringId = s->message.stringId;
    message.text.operator=(s->message.text);
    message.tlkFlag = s->message.tlkFlag;
    message.hasText = s->message.hasText;
    message.isLiteral = s->message.isLiteral;
    return this;
}
