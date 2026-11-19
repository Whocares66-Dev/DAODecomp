namespace Math {
struct Vector4f {
    float x, y, z, w;
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    ~ECDynArray();
    T* data;
    int unk4;
    int unk8;
};
}

// FUNCTION: 0x00573250
template<> ECBase::ECDynArray<ECBase::ECDynArray<Math::Vector4f> >::~ECDynArray()
{
    if (data) {
        delete[] data;
    }
}
