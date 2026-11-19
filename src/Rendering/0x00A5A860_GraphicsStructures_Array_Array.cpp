namespace Math {
struct Vector4f {
    float x, y, z, w;
};
}

namespace GraphicsStructures {
class Array {
public:
    Array(unsigned int capacity);
    void SetCapacity(unsigned int n);
private:
    int unk0, unk4, unk8;
};
}

// FUNCTION: 0x00A5A860
GraphicsStructures::Array::Array(unsigned int capacity)
{
    unk4 = 0;
    unk8 = 0;
    unk0 = 0;
    if (capacity != 0) {
        SetCapacity(capacity);
    }
}
