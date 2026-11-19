namespace Math {
class Vector4f {
public:
    float x;
    float y;
    float z;
    float w;
    Vector4f& operator=(const Vector4f& other);
};
}

// FUNCTION: 0x00461FA0
Math::Vector4f& Math::Vector4f::operator=(const Vector4f& other) {
    if (this != &other) {
        *(int*)&x = *(const int*)&other.x;
        *(int*)&y = *(const int*)&other.y;
        *(int*)&z = *(const int*)&other.z;
        *(int*)&w = *(const int*)&other.w;
    }
    return *this;
}
