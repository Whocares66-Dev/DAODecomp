namespace Math {
class Vector4f {
public:
    float x, y, z, w;
    Vector4f();
    ~Vector4f() {}
};
}

namespace GraphicsStructures {
template<class T> class Array;

template<>
class Array<Math::Vector4f> {
public:
    void SetCapacity(unsigned int n);
    Math::Vector4f* data;
    unsigned int size;
    unsigned int capacity;
};
}

// FUNCTION: 0x00A59FB0
void GraphicsStructures::Array<Math::Vector4f>::SetCapacity(unsigned int n)
{
    Math::Vector4f* old = data;
    capacity = n;
    data = new Math::Vector4f[n];
    for (unsigned int i = 0; i < size; ++i) {
        float* d = (float*)&data[i];
        float* s = (float*)&old[i];
        d[0] = s[0];
        d[1] = s[1];
        d[2] = s[2];
        d[3] = s[3];
    }
    if (old != 0) {
        delete[] old;
    }
}
