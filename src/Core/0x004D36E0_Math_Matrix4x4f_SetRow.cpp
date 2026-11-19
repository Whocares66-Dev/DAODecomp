namespace Math {
class Matrix4x4f {
public:
    void SetRow(unsigned int row, float* v);
    float v[16];
};
}

// FUNCTION: 0x004D36E0
void Math::Matrix4x4f::SetRow(unsigned int row, float* v)
{
    float* d = &this->v[row * 4];
    d[0] = v[0];
    d[1] = v[1];
    d[2] = v[2];
    d[3] = v[3];
}
