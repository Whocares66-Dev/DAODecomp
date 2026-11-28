#include <windows.h>
#include <string.h>
#include <wchar.h>

// Recreates the font with a replacement face name.
// FUNCTION: 0x00899E40
void __fastcall FUN_00899E40(void *self, void *, const wchar_t *name)
{
    if (name)
    {
        LOGFONTW font;
        memset(&font, 0, sizeof(font));
        HFONT *current = (HFONT *)((char *)self + 0x98);
        GetObjectW(*current, sizeof(font), &font);
        DeleteObject(*current);
        *current = 0;
        wcsncpy_s(font.lfFaceName, 32, name, 32);
        *current = CreateFontIndirectW(&font);
    }
}
