// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GASStyleSheetProto.h"

// FUNCTION: 0x009AD3E0
void CSSStringBuilder::Visit(const GASString &name, const GASValue &val, UByte flags)
{
    GUNUSED(flags);
    if (name == "fontFamily")
        *pDest += "font-family";
    else if (name == "fontSize")
        *pDest += "font-size";
    else if (name == "fontStyle")
        *pDest += "font-style";
    else if (name == "fontWeight")
        *pDest += "font-weight";
    else if (name == "letterSpacing")
        *pDest += "letter-spacing";
    else if (name == "marginLeft")
        *pDest += "margin-left";
    else if (name == "marginRight")
        *pDest += "margin-right";
    else if (name == "textAlign")
        *pDest += "text-align";
    else if (name == "textDecoration")
        *pDest += "text-decoration";
    else if (name == "textIndent")
        *pDest += "text-indent";
    else
        *pDest += name.ToCStr();
    *pDest += ":";
    *pDest += val.ToString(pEnv).ToCStr();
    *pDest += ";";
}
