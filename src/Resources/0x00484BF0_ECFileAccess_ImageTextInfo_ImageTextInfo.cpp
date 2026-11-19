#include <windows.h>
#include <new>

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

namespace ECFileAccess {
class ImageTextInfo {
public:
    std::map<std::wstring, std::wstring> entries;
    std::wstring defaultKey;
    std::wstring defaultValue;
    ~ImageTextInfo();
};
}

// FUNCTION: 0x00484BF0
ECFileAccess::ImageTextInfo::~ImageTextInfo()
{
}
