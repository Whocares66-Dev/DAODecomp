// LTCG probe helper: GRenderer::Cxform::SetIdentity's body (0x00979080), from the exe:
// M_[i][0] = 1, M_[i][1] = 0 for each of the 4 rows (written 1,1,1,1 then 0,0,0,0).
#include "gfx/GRenderer.h"

void GRenderer::Cxform::SetIdentity()
{
    M_[0][0] = 1.0f; M_[1][0] = 1.0f; M_[2][0] = 1.0f; M_[3][0] = 1.0f;
    M_[0][1] = 0.0f; M_[1][1] = 0.0f; M_[2][1] = 0.0f; M_[3][1] = 0.0f;
}
