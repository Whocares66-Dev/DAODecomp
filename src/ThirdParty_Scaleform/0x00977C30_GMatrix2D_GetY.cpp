// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include <gfx/GMatrix2D.h>

// FUNCTION: 0x00977C30
Float GMatrix2D::GetY() const
{
    return M_[1][2];
}
