#include <windows.h>

namespace std {
struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    char pad[0x45 - 12];
    char isNil;
};
template<class T> struct _Tree {
    static TreeNode* _Buynode();
};
template<class K, class V>
struct map {
    int unk0;
    TreeNode* head;
    unsigned size;
    map() {
        head = _Tree<map>::_Buynode();
        head->isNil = 1;
        head->parent = head;
        head->left = head;
        head->right = head;
        size = 0;
    }
    ~map();
};
struct wstring {
    int unk0[7];
    wstring();
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

namespace ECFileAccess {
class ImageTextInfo {
public:
    ImageTextInfo(std::wstring value);
    std::map<std::wstring, std::wstring> entries;
    std::wstring defaultKey;
    std::wstring defaultValue;
};
}

// FUNCTION: 0x00484B40
ECFileAccess::ImageTextInfo::ImageTextInfo(std::wstring value)
{
    defaultValue = value;
}
