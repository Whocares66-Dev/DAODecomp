// Candidate for 0x004F4D90 Graphics::TextureParameterMap::TextureParameterMap.

namespace Multithreading {
template<class T>
class SynchSafePointer {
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

struct TreeNode {
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    char pad[0x0d];
    char isNil;
};

namespace std {
template<class A, class B>
struct pair {};

template<class T>
struct _Tree {
    static void* _Buynode();
};

template<class K, class V>
struct map {
    map() {
        head = (TreeNode*)std::_Tree<std::pair<const wchar_t*, const wchar_t*> >::_Buynode();
        head->isNil = 1;
        head->parent = head;
        head->left = head;
        head->right = head;
        size = 0;
    }
    ~map();
    int pad0;
    TreeNode* head;
    unsigned int size;
};
}

namespace Graphics {
class TextureParameterMap {
public:
    TextureParameterMap(Multithreading::SynchSafePointer<int> handle_object);
    std::map<unsigned int, void*> map;
    unsigned int defaultKey;
    ResourceHandle defaultValue;
};
}

// FUNCTION: 0x004F4D90
Graphics::TextureParameterMap::TextureParameterMap(Multithreading::SynchSafePointer<int> handle_object)
{
    defaultValue.operator=((ResourceHandle*)&handle_object);
}
