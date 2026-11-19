class Vector3 {
public:
    float v[3];
    float& operator[](int i) { return v[i]; }
    const float& operator[](int i) const { return v[i]; }
    static Vector3* Cross(Vector3* out, const Vector3* a, const Vector3* b);
};

// FUNCTION: 0x00451AF0
Vector3* Vector3::Cross(Vector3* out, const Vector3* a, const Vector3* b)
{
    (*out)[0] = (*a)[1] * (*b)[2] - (*a)[2] * (*b)[1];
    (*out)[1] = (*a)[2] * (*b)[0] - (*a)[0] * (*b)[2];
    (*out)[2] = (*b)[1] * (*a)[0] - (*b)[0] * (*a)[1];
    return out;
}
