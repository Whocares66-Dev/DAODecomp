namespace Math {
struct Vector4f {
    float x, y, z, w;
};
}

namespace GraphicsStructures {
template <class T>
class Array {
public:
    Array(unsigned int capacity);
    void SetCapacity(unsigned int capacity);
private:
    int unk0, unk4, unk8;
};

template <>
class Array<Math::Vector4f> {
public:
    Array(unsigned int capacity);
    void SetCapacity(unsigned int capacity);
private:
    int unk0, unk4, unk8;
};
}

// FUNCTION: 0x0053F3D0
GraphicsStructures::Array<Math::Vector4f>::Array(unsigned int capacity)
{
    unk4 = 0;
    unk8 = 0;
    unk0 = 0;
    if (capacity != 0) {
        SetCapacity(capacity);
    }
}
