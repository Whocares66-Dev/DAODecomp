// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GMatrix2D.h"
#include "gfx/GTypes2DF.h"

// Moves the matrix to the rectangle's origin and scales down a rectangle larger
// than 32767 in either dimension; returns the (clamped) rectangle at the
// origin.
// From src/ThirdParty_Scaleform/0x009AF720_FUN_009AF720.cpp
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

#include "gfx/GFxArray.h"
#include "gfx/GFxNumber.h"
#include "gfx/GFxLog.h"
#include "gfx/GContainers.h"
#include <stdlib.h>

static bool GAS_ParseNumber(const char *strArg, GASNumber *retValArg)
{
    if (strArg == 0 || *strArg == 0)
        return false;
    char lead = *strArg;
    if ((lead >= '0' && lead <= '9') || lead == '+' || lead == '-' || lead == '.')
    {
        char *tail;
        *retValArg = (GASNumber)strtod(strArg, &tail);
        if (tail == 0 || *tail == 0)
            return true;
    }
    return false;
}
