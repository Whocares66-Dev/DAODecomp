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

// Appends a C-string line to font search path info by wrapping it in GFxString.
// FUNCTION: 0x0099E250
static void __declspec(noinline) FUN_0099E250(GFxFontSearchPathInfo* pinfo, const char* line) {
    FUN_0099E1B0(pinfo, GFxString(line));
}

void EmitCall(GFxFontSearchPathInfo* pinfo, const char* line) {
    FUN_0099E250(pinfo, line);
}
