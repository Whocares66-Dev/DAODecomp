// Candidate for 0x00535440 GraphicsStructures::SpeedTreeModel::KindGeometry::KindGeometry.

namespace std {
struct _Node {
    _Node* _Left;
    _Node* _Parent;
    _Node* _Right;
    int _Pad[2];
    unsigned char _Color;
    unsigned char _Isnil;
};

template<class K, class V>
struct _Tree {
    _Node* _Buynode();
    int _Pad0;
    _Node* _Head;
    unsigned _Size;
};
}

template<class K, class V>
struct Map {
    ~Map();
    Map() {
        map._Head = map._Buynode();
        map._Head->_Isnil = 1;
        map._Head->_Parent = map._Head;
        map._Head->_Left = map._Head;
        map._Head->_Right = map._Head;
        map._Size = 0;
        defaultValue = 0;
    }
    std::_Tree<K, V> map;
    int defaultValue_pad;
    int defaultValue;
};

template<class T>
struct FixedArray {
    FixedArray(unsigned int count);
    ~FixedArray();
    unsigned int _Count;
    T* _Data;
};

namespace CSpeedTreeRT {
struct SGeometry {
    SGeometry();
    char _Bytes[0x198];
};
}

namespace GraphicsStructures {
namespace SpeedTreeModel {
class KindGeometry {
public:
    KindGeometry();
    void* vertexElements;
    unsigned int vertexSize;
    unsigned int vertexCount;
    Map<int, int> elementKinds;
    FixedArray<unsigned int> indices;
    CSpeedTreeRT::SGeometry sdkGeometry;
};
}
}

// FUNCTION: 0x00535440
GraphicsStructures::SpeedTreeModel::KindGeometry::KindGeometry()
    : indices(0)
{
    vertexElements = 0;
    vertexSize = 0;
    vertexCount = 0;
}
