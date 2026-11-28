#pragma pack(push, 4)
namespace ECBase
{
template <class T> struct ECDynArray
{
    void *operator=(void *other);
    char pad[0x10];
};
} // namespace ECBase

struct MapNode
{
    MapNode *_Left;
    MapNode *_Parent;
    MapNode *_Right;
    unsigned long long _Key;
    char pad[0x10];
    bool _Color;
    bool _Isnil;
};

namespace std
{
template <class T> struct vector
{
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector()
    {
        _Tidy();
    }
    char pad[0x10];
};

template <class K, class V> struct _Tree
{
    _Tree()
    {
        _Head = _Buynode();
        ((MapNode *)_Head)->_Isnil = true;
        ((MapNode *)_Head)->_Parent = (MapNode *)_Head;
        ((MapNode *)_Head)->_Left = (MapNode *)_Head;
        ((MapNode *)_Head)->_Right = (MapNode *)_Head;
        _Size = 0;
    }
    ~_Tree();
    void *_Buynode();
    int unk0;
    void *_Head;
    int _Size;
};
} // namespace std

struct Map
{
    std::_Tree<unsigned long long, std::vector<unsigned int> > map;
    unsigned long long defaultKey;
    std::vector<unsigned int> defaultValue;

    Map(std::vector<void *> a1);
};
#pragma pack(pop)

// FUNCTION: 0x006889D0
Map::Map(std::vector<void *> a1) : map(), defaultValue(0)
{
    ((ECBase::ECDynArray<unsigned int> *)&defaultValue)->operator=((void *)&a1);
}
