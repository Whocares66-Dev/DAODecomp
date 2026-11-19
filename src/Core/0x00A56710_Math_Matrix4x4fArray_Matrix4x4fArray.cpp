// Candidate for 0x00A56710 Math::Matrix4x4fArray::Matrix4x4fArray.

namespace Stub {
    void NoOp(void* self);
}

namespace Math {
class Matrix4x4f {
public:
    int pad[16];
    Matrix4x4f();
    ~Matrix4x4f();
};

class Matrix4x4fArray {
public:
    void* data;
    unsigned int count;
    Matrix4x4fArray(unsigned int count);
    void Clear();
};
}

// FUNCTION: 0x00A56710
Math::Matrix4x4fArray::Matrix4x4fArray(unsigned int n)
{
    this->data = 0;
    this->count = n;
    if (n > 0) {
        this->data = new Math::Matrix4x4f[n];
    }
}
