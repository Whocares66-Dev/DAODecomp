#pragma once
#include <map>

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
namespace Graphics {
class TextureParameterMap : public std::map<unsigned int, Multithreading::SynchSafePointer<int> > {
public:
    TextureParameterMap(Multithreading::SynchSafePointer<int> handle_object);
    ~TextureParameterMap();
    unsigned int defaultKey;
    ResourceHandle defaultValue;
};
}
