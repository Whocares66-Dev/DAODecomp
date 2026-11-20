// Candidate for 0x007BD6C0 Map<unsigned int,RefHandle>::Map.

namespace Multithreading {
template<class T>
class SynchSafePointer {
public:
    SynchSafePointer(void* object);
    void Release();
    ~SynchSafePointer() { Release(); }
    int pad;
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
    int pad1;
};
}

class Map {
public:
    std::map<unsigned int, void*> map;
    ResourceHandle defaultValue;
    Map(Multithreading::SynchSafePointer<int> handlePtr, int handleFlag);
};

// FUNCTION: 0x007BD6C0
Map::Map(Multithreading::SynchSafePointer<int> handlePtr, int handleFlag)
    : map(), defaultValue()
{
    defaultValue.operator=((ResourceHandle*)&handlePtr);
}
