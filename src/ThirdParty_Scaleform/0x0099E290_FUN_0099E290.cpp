// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxString.h"

struct GFxFontSearchPathInfo {
    int Indent;
    GFxString Info;
};

static void __declspec(noinline) FUN_0099E1B0(GFxFontSearchPathInfo* pinfo, const GFxString& line) {
    if (pinfo) {
        GFxString indent("   ");
        for (int i = 0; i < pinfo->Indent; ++i)
            pinfo->Info += indent;
        pinfo->Info += line + "\n";
    }
}

// Appends three concatenated C-strings to font search path info.
// FUNCTION: 0x0099E290
static void __declspec(noinline) FUN_0099E290(GFxFontSearchPathInfo* pinfo, const char* s1, const char* s2, const char* s3) {
    if (pinfo) {
        FUN_0099E1B0(pinfo, GFxString(s1) + GFxString(s2) + GFxString(s3));
    }
}

void EmitCall(GFxFontSearchPathInfo* pinfo, const char* s1, const char* s2, const char* s3) {
    FUN_0099E290(pinfo, s1, s2, s3);
}
