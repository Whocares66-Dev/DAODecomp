// Candidate for 0x00A616B0 AnimBase::TreeClipCache::~TreeClipCache.

class AnimClip;

namespace ECMemory {
void operator_delete(void* p);
}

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

template<class K, class V>
struct map {
    void clear();
    struct iterator { map* owner; _Tree_node* node; };
    iterator FUN_006804E0(iterator a, iterator b);
    ~map() {
        _Tree_node* l = head->left;
        void* tmp[2];
        iterator a = {this, l}; iterator b = {this, head}; FUN_006804E0(a,b);
        void* p = head;
        ECMemory::operator_delete(p);
        head = 0;
        size = 0;
    }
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
    ~TreeClipCache();
    int refCount;
    std::map<int, AnimClip*> gadByRow;
    std::map<int, ClipEventsEntry*> eventsByRow;
};
}

// FUNCTION: 0x00A616B0
AnimBase::TreeClipCache::~TreeClipCache()
{
    gadByRow.clear();
    eventsByRow.clear();
}
