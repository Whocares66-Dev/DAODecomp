// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include <gfx/GMatrix2D.h>

// FUNCTION: 0x00977C20
Float GMatrix2D::GetX() const
{
    return M_[0][2];
}
