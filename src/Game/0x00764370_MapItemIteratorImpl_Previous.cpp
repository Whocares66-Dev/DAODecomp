void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class K> struct _Tree_const_iterator {
    void _Dec();
};
}

class ItemIteratorImpl {
public:
    virtual ~ItemIteratorImpl();
};

struct MapItemHeader {
    int* first;
};

struct MapItemMap {
    char pad0[4];
    MapItemHeader* head;
};

struct TreeIter {
    MapItemMap* owner;
    int* node;
    unsigned char valid;
};

class MapItemIteratorImpl : public ItemIteratorImpl {
public:
    MapItemMap* map;
    TreeIter it;
    void Previous();
};

// FUNCTION: 0x00764370
void MapItemIteratorImpl::Previous() {
    TreeIter* iter = &it;
    MapItemMap* m = map;
    if (iter->valid != 0) {
        int* first = m->head->first;
        if (iter->owner == 0 || iter->owner != m) {
            _invalid_parameter_noinfo();
        }
        if (iter->node == first) {
            iter->valid = 0;
        } else {
            ((std::_Tree_const_iterator<int>*)iter)->_Dec();
        }
    }
}
