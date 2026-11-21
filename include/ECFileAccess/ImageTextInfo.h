#pragma once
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
template<class T> struct _Tree { static TreeNode* _Buynode(); };
struct wstring {
    int unk0[7];
    wstring();
    wstring(const wchar_t* s);
    wstring(const wstring& other);
    ~wstring();
    wstring& operator=(const wstring& other);
};
template<class K, class V> struct map {
    int unk0;
    TreeNode* head;
    unsigned size;
    map(const map& other);
    map() {
        head = _Tree<map>::_Buynode();
        head->isNil = 1;
        head->parent = head;
        head->left = head;
        head->right = head;
        size = 0;
    }
    struct iterator { map* tree; TreeNode* node; };
    iterator begin() { iterator it; it.tree = this; it.node = head->left; return it; }
    iterator end() { iterator it; it.tree = this; it.node = head; return it; }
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
    ImageTextInfo(const ImageTextInfo& other);
    ImageTextInfo(std::wstring value);
    ~ImageTextInfo();
    std::map<std::wstring, std::wstring> entries;
    std::wstring defaultKey;
    std::wstring defaultValue;
};
}
