namespace Math {
struct Vector4f {
    float x, y, z, w;
};
}

struct Vector3 {
    float x, y, z;
    struct Zero {
        static Vector3 s_vector;
        static unsigned int s_guard;
    };
};

namespace ECBase {
template <class T>
class ECDynArray {
public:
    void* At(unsigned int index);
    int unk0;
    unsigned int count;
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
    virtual ~CDataArrays();
    virtual bool Equals(const void* other);
    virtual bool NotEquals(unsigned int arg);
    CDataArraysData CDataArrays_data;

    Vector3* GetVector(unsigned int index);
};

// FUNCTION: 0x00A59F10
Vector3* CDataArrays::GetVector(unsigned int index)
{
    ECBase::ECDynArray<Math::Vector4f>* arr = (ECBase::ECDynArray<Math::Vector4f>*)CDataArrays_data.vectors;
    if (arr != 0 && index < arr->count) {
        return (Vector3*)arr->At(index);
    }
    if ((Vector3::Zero::s_guard & 1) == 0) {
        Vector3::Zero::s_guard = Vector3::Zero::s_guard | 1;
        Vector3::Zero::s_vector.x = 0.0f;
        Vector3::Zero::s_vector.y = 0.0f;
        Vector3::Zero::s_vector.z = 0.0f;
    }
    return &Vector3::Zero::s_vector;
}
