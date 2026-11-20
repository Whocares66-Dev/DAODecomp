class GMatrix2D {
public:
    float m00, m01, m02, m10, m11;
    float GetDeterminant() const;
};

// FUNCTION: 0x00977C00
float GMatrix2D::GetDeterminant() const
{
    return m11 * m00 - m10 * m01;
}
