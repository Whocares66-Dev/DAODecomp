// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GMatrix2D.h"
#include "gfx/GTypes2DF.h"

// Moves the matrix to the rectangle's origin and scales down a rectangle larger
// than 32767 in either dimension; returns the (clamped) rectangle at the
// origin.
// FUNCTION: 0x009AF720
void FUN_009AF720(GMatrix2D *matrix, const GRectF *rect, GRectF *out)
{
    matrix->PrependTranslation(rect->Left, rect->Top);
    Float sx = 1.0f;
    Float w = rect->Width();
    if (w > 32767.0)
    {
        sx = w / 32767.0f;
        w = 32767.0f;
    }
    Float sy = 1.0f;
    Float h = rect->Height();
    if (h > 32767.0)
    {
        sy = h / 32767.0f;
        h = 32767.0f;
    }
    matrix->PrependScaling(sx, sy);
    out->SetRect(0, 0, GSizeF(w, h));
}