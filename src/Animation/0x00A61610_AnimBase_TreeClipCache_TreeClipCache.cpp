// Candidate for 0x00A61610 AnimBase::TreeClipCache::TreeClipCache.

class AnimClip;

namespace AnimBase {
class ClipEventsEntry;
}

namespace std {
struct _Tree_node {
    _Tree_node* left;
    _Tree_node* parent;
    _Tree_node* right;
    char pad[9];
    char isNil;
};

struct _Tree {
    _Tree_node* _Buynode();
};

template<class K, class V>
struct map {
    map() {
        head = ((_Tree*)this)->_Buynode();
        head->isNil = 1;
        head->parent = head;
        head->left = head;
        head->right = head;
        size = 0;
        pad2 = 0;
    }
    ~map();
    int pad0;
    _Tree_node* head;
    int size;
    int pad1;
    int pad2;
};
}

namespace AnimBase {
class TreeClipCache {
public:
    TreeClipCache();
    int refCount;
    std::map<int, AnimClip*> gadByRow;
    std::map<int, ClipEventsEntry*> eventsByRow;
};
}

// FUNCTION: 0x00A61610
AnimBase::TreeClipCache::TreeClipCache()
{
    refCount = 0;
}
