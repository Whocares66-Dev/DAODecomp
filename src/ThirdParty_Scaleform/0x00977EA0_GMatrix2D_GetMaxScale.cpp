#include <math.h>
class GMatrix2D { public: float M[2][3]; float GetMaxScale() const; };
// FUNCTION: 0x00977EA0
float GMatrix2D::GetMaxScale() const
{
    float fVar1 = M[0][0] * M[0][0] + M[1][0] * M[1][0];
    float fVar2 = M[0][1] * M[0][1] + M[1][1] * M[1][1];
    float fVar3 = fVar2 < fVar1 ? fVar1 : fVar2;
    return sqrtf(fVar3);
}