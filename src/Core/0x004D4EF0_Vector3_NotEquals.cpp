class Vector3 {
public:
    float x;
    float y;
    float z;
    static bool Equals(const Vector3* a, const Vector3* b);
    static bool NotEquals(const Vector3* a, const Vector3* b);
};

// FUNCTION: 0x004D4EF0
bool Vector3::NotEquals(const Vector3* a, const Vector3* b)
{
    return !Equals(a, b);
}
