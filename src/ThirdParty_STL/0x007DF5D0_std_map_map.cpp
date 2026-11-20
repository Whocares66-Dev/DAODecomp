#pragma pack(push, 4)
namespace Math {
struct VectorUA4f { float x, y, z, w; };
struct Vector4f { float x, y, z, w; };
}
namespace ECBase {
template<class T> struct ECDynArray {
    void* operator=(void* other);
    char pad[0x10];
};
}

struct MapNode {
    MapNode* _Left;
    MapNode* _Parent;
    MapNode* _Right;
    unsigned _Key;
    char pad[0x10];
    bool _Color;
    bool _Isnil;
};

namespace std {
template<class T> struct list {
    list(unsigned int count);
    void _Tidy() throw();
    ~list() { _Tidy(); }
    char pad[0x10];
};

template<class K, class V> struct _Tree {
    _Tree() {
        _Head = _Buynode();
        ((MapNode*)_Head)->_Isnil = true;
        ((MapNode*)_Head)->_Parent = (MapNode*)_Head;
        ((MapNode*)_Head)->_Left = (MapNode*)_Head;
        ((MapNode*)_Head)->_Right = (MapNode*)_Head;
        _Size = 0;
    }
    ~_Tree();
    void* _Buynode();
    int unk0;
    void* _Head;
    int _Size;
};
}

struct Map {
    std::_Tree<unsigned int, Math::VectorUA4f> map;
    int pad0[1];
    std::list<Math::Vector4f> defaultValue;

    Map(std::list<void*> a1);
};
#pragma pack(pop)

// FUNCTION: 0x007DF5D0
Map::Map(std::list<void*> a1)
    : map(), defaultValue(0)
{
    ((ECBase::ECDynArray<Math::VectorUA4f>*)&defaultValue)->operator=((void*)&a1);
}
