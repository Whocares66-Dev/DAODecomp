#include "EC/RoomBounds.h"  // verified class header (tools/adopt.py)
void __cdecl operator_delete(void* p);

namespace std {


template<class K, class V>
struct map {
    struct TreeIter {
        void* tree;
        void* node;
        TreeIter(void* t, void* n) : tree(t), node(n) {}
    };
    int unk0;
    void* head;
    int size;
    TreeIter FUN_005C95C0(TreeIter first, TreeIter last);
    ~map() {
        FUN_005C95C0(TreeIter(this, *(void**)head), TreeIter(this, head));
        operator_delete(head);
        head = 0;
        size = 0;
    }
};
}

namespace EC {


class RoomBoundsMap : public std::map<int, RoomBounds> {
public:
    char pad0[0x28 - sizeof(std::map<int, RoomBounds>)];
    std::wstring label;
    ~RoomBoundsMap();
};
}

// FUNCTION: 0x005C9B80 EC::RoomBoundsMap::~RoomBoundsMap
EC::RoomBoundsMap::~RoomBoundsMap()
{
}
