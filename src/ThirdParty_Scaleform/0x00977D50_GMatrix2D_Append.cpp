class GMatrix2D {
public:
    float M[2][3];
    GMatrix2D& Append(const GMatrix2D& m);
};
// FUNCTION: 0x00977D50
GMatrix2D& GMatrix2D::Append(const GMatrix2D& m)
{
    GMatrix2D t;
    t.M[0][0] = M[0][0]; t.M[0][1] = M[0][1]; t.M[0][2] = M[0][2];
    t.M[1][0] = M[1][0]; t.M[1][1] = M[1][1]; t.M[1][2] = M[1][2];
    M[0][0] = t.M[1][0] * m.M[0][1] + t.M[0][0] * m.M[0][0];
    M[1][0] = t.M[1][0] * m.M[1][1] + t.M[0][0] * m.M[1][0];
    M[0][1] = t.M[1][1] * m.M[0][1] + t.M[0][1] * m.M[0][0];
    M[1][1] = t.M[1][1] * m.M[1][1] + t.M[0][1] * m.M[1][0];
    M[0][2] = t.M[1][2] * m.M[0][1] + t.M[0][2] * m.M[0][0] + m.M[0][2];
    M[1][2] = t.M[1][2] * m.M[1][1] + t.M[0][2] * m.M[1][0] + m.M[1][2];
    return *this;
}

