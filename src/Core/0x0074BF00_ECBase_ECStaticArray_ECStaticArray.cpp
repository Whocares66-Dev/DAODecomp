namespace Math {
struct Vector3 {
    float x, y, z, w;
    Vector3();
};
struct Vector4f {
    float x, y, z, w;
};
}

namespace ECBase {
struct ECStaticArray {
    Math::Vector4f* data;
    unsigned int count;
    static Math::Vector4f s_default;
    ECStaticArray(unsigned int count);
    void* At(unsigned int index);
};
}

// FUNCTION: 0x0074BF00
ECBase::ECStaticArray::ECStaticArray(unsigned int count)
{
    data = 0;
    this->count = count;
    if (count > 0) {
        data = (Math::Vector4f*)new Math::Vector3[count];
    }
}
