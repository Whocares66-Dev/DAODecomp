#include "gfx/GMatrix2D.h"
#include <math.h>

// FUNCTION: 0x00977B30
GEXPORT void GMatrix2D::SetInverse(const GMatrix2D& m)
{
    float det = m.M_[0][0] * m.M_[1][1] - m.M_[1][0] * m.M_[0][1];
    if (det == 0.0f) {
        SetIdentity();
        M_[0][2] = -m.M_[0][2];
        M_[1][2] = -m.M_[1][2];
        return;
    }
    det = 1.0f / det;
    M_[0][0] = det * m.M_[1][1];
    M_[1][1] = m.M_[0][0] * det;
    M_[0][1] = -m.M_[0][1] * det;
    M_[1][0] = -m.M_[1][0] * det;
    M_[0][2] = -(M_[0][0] * m.M_[0][2] + (*(volatile const float*)&M_[0][1]) * m.M_[1][2]);
    M_[1][2] = -(m.M_[1][2] * M_[1][1] + (*(volatile const float*)&M_[1][0]) * m.M_[0][2]);
}
GEXPORT void GMatrix2D::SetIdentity()
{
    M_[0][0] = 1.0f; M_[0][1] = 0.0f; M_[0][2] = 0.0f;
    M_[1][0] = 0.0f; M_[1][2] = 0.0f; M_[1][1] = 1.0f;
}

// FUNCTION: 0x00977EA0
GEXPORT Float GMatrix2D::GetMaxScale() const
{
    float fVar1 = M_[0][0] * M_[0][0] + M_[1][0] * M_[1][0];
    float fVar2 = M_[0][1] * M_[0][1] + M_[1][1] * M_[1][1];
    float fVar3 = fVar2 < fVar1 ? fVar1 : fVar2;
    return sqrtf(fVar3);
}
