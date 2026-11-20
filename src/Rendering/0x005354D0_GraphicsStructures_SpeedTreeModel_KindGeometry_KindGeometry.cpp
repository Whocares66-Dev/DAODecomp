#include <windows.h>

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
    struct iterator {
        iterator(_Node* p, const _Tree* c) : _Mycont(c), _Ptr(p) {}
        const _Tree* _Mycont;
        _Node* _Ptr;
    };
    iterator begin() { return iterator(_Head->_Left, this); }
    iterator end() { return iterator(_Head, this); }
    iterator erase(iterator first, iterator last);
    ~_Tree() { _Tidy(); }
    void _Tidy() {
        erase(begin(), end());
        operator delete(_Head);
        _Head = 0;
        _Size = 0;
    }
    int _Pad0;
    _Node* _Head;
    unsigned _Size;
};
}

namespace CSpeedTreeRT {
struct SGeometry {
    ~SGeometry();
    char _Bytes[0x198];
};
}

namespace Core {
struct PointerArray {
    void Free() throw();
};
}

struct Stub {
    int GetDword_0x0();
};

namespace Graphics {
void* __cdecl GetSubmitDriver();
}

struct Driver {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26();
    virtual void DestroyBatch(void* b);
};
struct Map {
    std::_Tree<int, int> map;
    int defaultValue_pad;
    int defaultValue;
};

struct FixedArray {
    int* _Data;
    unsigned int _Count;
    ~FixedArray() throw() {
        ((Core::PointerArray*)this)->Free();
    }
};

namespace GraphicsStructures {
namespace SpeedTreeModel {
class KindGeometry {
public:
    ~KindGeometry();
    void* vertexElements;
    unsigned int vertexSize;
    unsigned int vertexCount;
    Map elementKinds;
    FixedArray indices;
    CSpeedTreeRT::SGeometry sdkGeometry;
};
}
}

// FUNCTION: 0x005354D0
GraphicsStructures::SpeedTreeModel::KindGeometry::~KindGeometry()
{
    if (vertexElements != 0) {
        operator delete(vertexElements);
    }
    unsigned int n = indices._Count;
    int* arr = (int*)((Stub*)&indices)->GetDword_0x0();
    Driver* drv = (Driver*)Graphics::GetSubmitDriver();
    for (unsigned int i = 0; i < n; i++) {
        if (arr[i] != 0) {
            drv->DestroyBatch((void*)arr[i]);
        }
    }
}
