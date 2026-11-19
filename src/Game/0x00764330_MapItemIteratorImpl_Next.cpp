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

struct Elem;

namespace std {
template<class T> struct _Tree {
    struct const_iterator {
        MapItemTreeOwner* owner;
        MapItemNode* node;
        unsigned char valid;
        void operator++();
    };
};
}

class MapItemIteratorImpl : public ItemIteratorImpl {
public:
    MapItemTreeOwner* map;
    std::_Tree<Elem>::const_iterator it;
    void Next();
};

// FUNCTION: 0x00764330
void MapItemIteratorImpl::Next() {
    std::_Tree<Elem>::const_iterator* p = &it;
    MapItemTreeOwner* m = map;
    if (p->valid != 0) {
        p->operator++();
        MapItemNode* h = m->head;
        if (p->owner == 0 || p->owner != m) {
            _invalid_parameter_noinfo();
        }
        if (p->node == h) {
            p->valid = 0;
        }
    }
}
