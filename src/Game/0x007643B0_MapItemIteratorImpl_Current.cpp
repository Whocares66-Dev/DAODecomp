void __cdecl _invalid_parameter_noinfo();

class ItemIteratorImpl {
public:
    virtual ~ItemIteratorImpl();
};

struct MapItemNode {
    char pad0[0x10];
    int value;
};

struct MapItemTreeOwner {
    char pad0[4];
    MapItemNode* head;
};

struct MapItemMap {
    char pad0[0x10];
    int head;
};

struct TreeIter {
    MapItemTreeOwner* owner;
    MapItemNode* node;
    int* Ptr() {
        if (owner == 0) {
            _invalid_parameter_noinfo();
        }
        if (node == owner->head) {
            _invalid_parameter_noinfo();
        }
        return &node->value;
    }
};

class MapItemIteratorImpl : public ItemIteratorImpl {
public:
    MapItemMap* map;
    TreeIter it;
    unsigned char valid;
    int Current();
};

// FUNCTION: 0x007643B0
int MapItemIteratorImpl::Current() {
    MapItemMap* m = map;
    int* p;
    if (valid != 0) {
        p = it.Ptr();
    } else {
        p = &m->head;
    }
    return *p;
}
