// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxLoader.h"
#include "gfx/GFunctions.h"
#include "gfx/GUTF8Util.h"

// FUNCTION: 0x0090C3A0
bool GFxURLBuilder::IsPathAbsolute(const char* path)
{
    if (!path || !*path) return true;
    int c = GUTF8Util::DecodeNextChar(&path);
    if (c == '/' || c == '\\') return true;
    while (c) {
        if (c == ':') {
            c = GUTF8Util::DecodeNextChar(&path);
            if (c == '/' || c == '\\') return true;
        } else if (c == '/' || c == '\\') {
            return false;
        }
        c = GUTF8Util::DecodeNextChar(&path);
    }
    return false;
}
