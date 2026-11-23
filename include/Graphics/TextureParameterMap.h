#pragma once
#pragma push_macro("ResourceHandle")
#undef ResourceHandle
#include "ResourceHandle.h"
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

struct TextureParameterMapResourceHandle {
    Multithreading::SynchSafePointer<int> ptr;
    TextureParameterMapResourceHandle() : ptr(0) {}
    void operator=(ResourceHandle* other);
};
#pragma pop_macro("ResourceHandle")
#ifdef ResourceHandle
// Older includers give the map's owning handle a translation-unit-local name.
typedef TextureParameterMapResourceHandle ResourceHandle;
#endif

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
    TextureParameterMapResourceHandle defaultValue;
};
}
