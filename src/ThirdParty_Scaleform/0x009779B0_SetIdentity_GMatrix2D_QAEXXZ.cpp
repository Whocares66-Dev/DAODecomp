// Candidate for 0x009779B0 ?SetIdentity@GMatrix2D@@QAEXXZ. Check: python tools/daocheck.py <this file>

class GMatrix2D
{
public:
    float M[2][3];
    void SetIdentity();
};

// FUNCTION: 0x009779B0
void GMatrix2D::SetIdentity()
{
    M[0][0] = 1.0f;
    M[0][1] = 0.0f;
    M[0][2] = 0.0f;
    M[1][0] = 0.0f;
    M[1][2] = 0.0f;
    M[1][1] = 1.0f;
}
