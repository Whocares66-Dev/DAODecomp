// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFile.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxPlayerImpl.h"

// Reads a LoadVars file (UTF-8 or UTF-16 with a byte order mark) into pdata.
// From src/ThirdParty_Scaleform/0x0094EFC0_FUN_0094EFC0.cpp
// FUNCTION: 0x0094EFC0
bool GFx_ReadLoadVariables(GFile *pfile, GFxString *pdata, SInt *pfileLen)
{
    *pfileLen = pfile->GetLength();
    if (!*pfileLen)
        return false;
    GFxString str;
    UInt16 *pbuf = (UInt16 *)GMemory::Alloc(*pfileLen);
    pfile->Read((UByte *)pbuf, *pfileLen);
    SInt length = *pfileLen;
    UInt16 bom = *pbuf;
    if (bom == 0xFEFF)
    {
        UInt16 *p = pbuf + 1;
        SInt n = length / 2 - 1;
        for (SInt i = 0; i < n; ++i)
        {
            p[i] = p[i];
        }
        str.AppendString(reinterpret_cast<const wchar_t *>(p), n);
    }
    else if (bom == 0xFFFE)
    {
        UInt16 *p = pbuf + 1;
        SInt n = length / 2 - 1;
        for (SInt i = 0; i < n; ++i)
            p[i] = (p[i] << 8) | (p[i] >> 8);
        str.AppendString(reinterpret_cast<const wchar_t *>(p), n);
    }
    else
    {
        char *p = (char *)pbuf;
        if (length > 2 && (UByte)p[0] == 0xEF && (UByte)p[1] == 0xBB && (UByte)p[2] == 0xBF)
            str.AppendString(p + 3, length - 3);
        else
            str.AppendString(p, length);
    }
    GASGlobalContext::Unescape(str.ToCStr(), str.GetSize(), pdata);
    GMemory::Free(pbuf);
    return true;
}
