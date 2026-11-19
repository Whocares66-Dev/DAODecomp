#include <xmmintrin.h>

namespace Math {
struct __declspec(align(16)) Vector4f {
    float x, y, z, w;
};
}

namespace GraphicsStructures {
template<class T>
class Array {
public:
    Array(unsigned int capacity);
    void SetSize(unsigned int n);
    int pad0;
    unsigned int size;
    int pad8;
};
}

namespace ECBase {
template<class T>
class ECDynArray {
public:
    void* At(unsigned int index);
};
}

struct CDataArraysData {
    void* integers;
    void* floats;
    void* flags;
    void* objects;
    void* strings;
    void* vectors;
    void* quaternions;
};

class CDataArrays {
public:
    CDataArrays();
    virtual ~CDataArrays();
    virtual bool Equals(const void* other);
    virtual bool NotEquals(unsigned int arg);
    CDataArraysData CDataArrays_data;
    void SetVector(unsigned int index, Math::Vector4f* value);
};

// FUNCTION: 0x00A5A9B0
void CDataArrays::SetVector(unsigned int index, Math::Vector4f* value)
{
    if (CDataArrays_data.vectors == 0) {
        CDataArrays_data.vectors = new GraphicsStructures::Array<Math::Vector4f>(0);
    }
    GraphicsStructures::Array<Math::Vector4f>* arr = (GraphicsStructures::Array<Math::Vector4f>*)CDataArrays_data.vectors;
    if (arr != 0) {
        if (index >= arr->size) {
            arr->SetSize(index + 1);
        }
        Math::Vector4f* dst = (Math::Vector4f*)((ECBase::ECDynArray<Math::Vector4f>*)CDataArrays_data.vectors)->At(index);
        *(__m128*)dst = *(__m128*)value;
    }
}
