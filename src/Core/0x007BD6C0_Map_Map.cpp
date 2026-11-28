// Candidate for 0x007BD6C0 Map<unsigned int,RefHandle>::Map.

#include "ResourceHandle.h" // verified class header (tools/adopt.py)
namespace Multithreading
{
template <class T> class SynchSafePointer
{
  public:
    SynchSafePointer(void *object);
    void Release();
    ~SynchSafePointer()
    {
        Release();
    }
    int pad;
};
} // namespace Multithreading

struct DefaultHandle
{
    Multithreading::SynchSafePointer<int> ptr;
    DefaultHandle() : ptr(0)
    {
    }
};

struct TreeNode
{
    TreeNode *left;
    TreeNode *parent;
    TreeNode *right;
    char pad[0x0d];
    char isNil;
};

namespace std
{
template <class A, class B> struct pair
{
};

template <class T> struct _Tree
{
    static void *_Buynode();
};

template <class K, class V> struct map
{
    map()
    {
        head = (TreeNode *)std::_Tree<std::pair<const wchar_t *, const wchar_t *> >::_Buynode();
        head->isNil = 1;
        head->parent = head;
        head->left = head;
        head->right = head;
        size = 0;
    }
    ~map();
    int pad0;
    TreeNode *head;
    unsigned int size;
    int pad1;
};
} // namespace std

class Map
{
  public:
    std::map<unsigned int, void *> map;
    DefaultHandle defaultValue;
    Map(Multithreading::SynchSafePointer<int> handlePtr, int handleFlag);
};

// FUNCTION: 0x007BD6C0
Map::Map(Multithreading::SynchSafePointer<int> handlePtr, int handleFlag) : map(), defaultValue()
{
    ((ResourceHandle *)&defaultValue)->operator=(*(const ResourceHandle *)&handlePtr);
}
