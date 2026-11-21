#pragma once

namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    SynchSafePointer(void* object);
    void Release();
    ~SynchSafePointer() { Release(); }
    int pad[2];
};
}
struct ResourceHandle {
    Multithreading::SynchSafePointer<int> ptr;
    ResourceHandle() : ptr(0) {}
    void operator=(ResourceHandle* other);
};
void __cdecl operator_delete(void* p);
struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    char pad[0x0d];
    char isNil;
};
struct TreeIter {
    void* tree;
    void* node;
    TreeIter(void* t, void* n) : tree(t), node(n) {}
};
namespace std {
template<class A, class B> struct pair {};
template<class T> struct _Tree { static void* _Buynode(); };
template<class K, class V> struct map {
    map() {
        head = (TreeNode*)std::_Tree<std::pair<const wchar_t*, const wchar_t*> >::_Buynode();
        head->isNil = 1;
        head->parent = head;
        head->left = head;
        head->right = head;
        size = 0;
    }
    TreeIter erase(TreeIter first, TreeIter last);
    ~map() {
        erase(TreeIter(this, *(void**)head), TreeIter(this, head));
        operator_delete(head);
        head = 0;
        size = 0;
    }
    int pad0;
    TreeNode* head;
    unsigned int size;
};
}
namespace Graphics {
class TextureParameterMap : public std::map<unsigned int, Multithreading::SynchSafePointer<int> > {
public:
    TextureParameterMap(Multithreading::SynchSafePointer<int> handle_object);
    ~TextureParameterMap();
    unsigned int defaultKey;
    ResourceHandle defaultValue;
};
}
