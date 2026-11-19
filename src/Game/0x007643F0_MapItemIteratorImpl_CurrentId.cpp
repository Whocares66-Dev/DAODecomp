void __cdecl _invalid_parameter_noinfo();

namespace SmartData {
class Attribute {
public:
    void Get();
};
}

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
};

class MapItemIteratorImpl : public ItemIteratorImpl {
public:
    MapItemMap* map;
    TreeIter it;
    unsigned char valid;
    void CurrentId();
};

// FUNCTION: 0x007643F0
void MapItemIteratorImpl::CurrentId() {
    MapItemMap* m = map;
    int* p;
    if (valid != 0) {
        if (it.owner == 0) {
            _invalid_parameter_noinfo();
        }
        if (it.node == it.owner->head) {
            _invalid_parameter_noinfo();
        }
        p = &it.node->value;
    } else {
        p = &m->head;
    }
    ((SmartData::Attribute*)(*p + 4))->Get();
}
