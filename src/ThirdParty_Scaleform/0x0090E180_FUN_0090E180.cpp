// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "GFxFontMap.h"
#include "gfx/GFxStringHash.h"

class GFxFontMapImpl
{
    public:
    GFxStringHash<GFxFontMap::MapEntry> FontMap;
};

// Copies the mapping registered for a font name.
// FUNCTION: 0x0090E180
bool GFxFontMap::GetFontMapping(MapEntry* entryArg, const char *fontNameArg)
{
    if (!pImpl)
        return 0;
    MapEntry* foundVar;
    {
        GFxString nameVar(fontNameArg);
        foundVar = pImpl->FontMap.get(nameVar);
    }
    if (foundVar)
    {
        *entryArg = *foundVar;
        return 1;
    }
    return 0;
}
