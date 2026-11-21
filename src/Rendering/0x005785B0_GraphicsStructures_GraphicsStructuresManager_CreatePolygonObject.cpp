#include <xmmintrin.h>

namespace Math {
struct Vector4f { float v[4]; };
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    void* At(unsigned int index);
    static T s_default;
};
}

namespace GraphicsStructures {

template<class T> class Array : public ECBase::ECDynArray<T> {
public:
    Array(unsigned int capacity);
    ~Array() throw();
    void SetSize(unsigned int count);
    T* first;
    T* last;
    T* end;
};

class Object {
public:
    void CreateTriggerSubObject(const void* points, const void* triangleCorners, unsigned int pointCount, unsigned int cornerCount);
};

void* CreatePolygonPrimitive(void* points, unsigned int count, void* tri0, void* triLast, int a, int b);
void __cdecl TriangulatePolygon(void* indices, void* points, void* out);

class GraphicsStructuresManager {
public:
    void* CreatePolygonObject(void* points, unsigned int count, int a, int b);
};

}

namespace std {
template<class T> class vector {
public:
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    void resize(unsigned int n);
    void* proxy;
    T* first;
    T* last;
    T* end;
};
}

// FUNCTION: 0x005785B0
void* GraphicsStructures::GraphicsStructuresManager::CreatePolygonObject(void* points, unsigned int count, int a, int b)
{
    unsigned int index = 0;
    Array<Math::Vector4f> triangles(0);
    Array<Math::Vector4f> pointsArr(0);
    std::vector<unsigned int> indices(0);
    pointsArr.SetSize(count);
    indices.resize(count);
    if (count > 0) {
        __m128* src = (__m128*)points;
        do {
            unsigned int* p = indices.first;
            unsigned int n = p ? indices.last - p : 0;
            *(index < n ? p + index : &ECBase::ECDynArray<unsigned int>::s_default) = index;
            __m128* dst = (__m128*)pointsArr.At(index);
            index = index + 1;
            *dst = *src;
            src = src + 1;
        } while (index < count);
    }
    TriangulatePolygon(&indices, &pointsArr, &triangles);
    void* prim = CreatePolygonPrimitive(points, count, triangles.At(0), triangles.last, a, b);
    Object* this_00;
    if (prim != 0) {
        this_00 = (Object*)((char*)prim - 8);
    } else {
        this_00 = 0;
    }
    this_00->CreateTriggerSubObject(points, triangles.At(0), count, (unsigned int)triangles.last);
    return prim;
}
