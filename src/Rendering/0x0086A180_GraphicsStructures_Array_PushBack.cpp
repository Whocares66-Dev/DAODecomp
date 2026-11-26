namespace Math {
class Vector4f {
public:
    float x, y, z, w;
};
}

namespace GraphicsStructures {
class Array {
public:
    void SetCapacity(unsigned int n);
    void PushBack(Math::Vector4f* value);
private:
    Math::Vector4f* data;
    unsigned int size;
    unsigned int capacity;
};
}

// FUNCTION: 0x0086A180
void GraphicsStructures::Array::PushBack(Math::Vector4f* value)
{
    if (size == capacity) {
        double d;
        if (capacity != 0) {
            float f = (float)capacity;
            d = f * 1.4140000343322754;
        } else {
            d = 16.0;
        }
        SetCapacity((unsigned int)d);
    }
    Math::Vector4f* p = data + size;
    size = size + 1;
    if (p != value) {
        *p = *value;
    }
}
