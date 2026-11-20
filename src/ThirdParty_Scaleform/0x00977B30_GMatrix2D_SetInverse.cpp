class GMatrix2D {
public:
    float M[2][3];
    void SetIdentity();
    void SetInverse(const GMatrix2D& m);
};
// FUNCTION: 0x00977B30
void GMatrix2D::SetInverse(const GMatrix2D& m)
{
    float det = m.M[0][0] * m.M[1][1] - m.M[1][0] * m.M[0][1];
    if (det == 0.0f) {
        SetIdentity();
        M[0][2] = -m.M[0][2];
        M[1][2] = -m.M[1][2];
        return;
    }
    det = 1.0f / det;
    M[0][0] = det * m.M[1][1];
    M[1][1] = m.M[0][0] * det;
    M[0][1] = -m.M[0][1] * det;
    M[1][0] = -m.M[1][0] * det;
    M[0][2] = -(M[0][0] * m.M[0][2] + (*(volatile const float*)&M[0][1]) * m.M[1][2]);
    M[1][2] = -(m.M[1][2] * M[1][1] + (*(volatile const float*)&M[1][0]) * m.M[0][2]);
}
void GMatrix2D::SetIdentity()
{
    M[0][0] = 1.0f; M[0][1] = 0.0f; M[0][2] = 0.0f;
    M[1][0] = 0.0f; M[1][2] = 0.0f; M[1][1] = 1.0f;
}
