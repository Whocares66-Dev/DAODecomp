// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxMovieDef.h"
#include <stdlib.h>

// Parses a numeric frame index or looks the label up case-insensitively.
// FUNCTION: 0x0091A770
bool GFxMovieDataDef::TranslateFrameString(
const GFxStringHash<UInt> &namedFramesArg,
const char* labelArg, UInt* frameNumberArg, bool translateNumbersArg)
{
    if (!labelArg || !labelArg[0])
    return 0;

    if (translateNumbersArg)
    {

        bool digitFoundVar = 0;
        int iVar;

        for (iVar=0; labelArg[iVar] != 0; iVar++)
        {
            UByte chVar = labelArg[iVar];
            if ((chVar>='0') && (chVar <= '9'))
            {
                digitFoundVar = 1;
                continue;
            }
            if (chVar == '+' || chVar == '-')
            {
                if (!digitFoundVar)
                continue;
            }
            if (chVar == ' ' || chVar == '\t')
            continue;

            goto translate_frame_label;
        }

        char* tailVar = 0;
        UInt numberVar = (UInt) strtod(labelArg, &tailVar);

        if (tailVar == labelArg || *tailVar != 0)
        return 0;

        *frameNumberArg = numberVar - 1;
        return 1;
    }

    translate_frame_label:

    return namedFramesArg.get_CaseInsensitive(GFxString(labelArg), frameNumberArg);
}
