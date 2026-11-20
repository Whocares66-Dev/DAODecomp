#include <windows.h>
#include <new>

namespace ECBase {
struct ECString {
    int pad[1];
};
template <class T>
struct ECDynArray {
    ~ECDynArray();
    int pad[4];
};
}

namespace std {
struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    char pad[0x45 - 12];
    char isNil;
};
struct wstring {
    int unk0[7];
    ~wstring();
};
template<class K, class V>
struct map {
    int unk0;
    TreeNode* head;
    unsigned size;
    struct iterator {
        map* tree;
        TreeNode* node;
    };
    iterator begin() {
        iterator it;
        it.tree = this;
        it.node = head->left;
        return it;
    }
    iterator end() {
        iterator it;
        it.tree = this;
        it.node = head;
        return it;
    }
    iterator erase(iterator first, iterator last);
    ~map() {
        erase(begin(), end());
        ::operator delete(head);
        head = 0;
        size = 0;
    }
};
}

class PlotDestinationMap {
public:
    std::map<ECBase::ECString, ECBase::ECDynArray<ECBase::ECString> > map;
    std::wstring defaultKey;
    ECBase::ECDynArray<ECBase::ECString> defaultValue;
    ~PlotDestinationMap();
};

// FUNCTION: 0x006F62C0
PlotDestinationMap::~PlotDestinationMap()
{
}
