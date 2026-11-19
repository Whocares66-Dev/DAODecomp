#include <wchar.h>
#pragma intrinsic(wcslen)

class Renderer {
public:
    static bool __stdcall StripHashComment(wchar_t* text);
};

// FUNCTION: 0x00472580
bool __stdcall Renderer::StripHashComment(wchar_t* text)
{
    if (text != 0) {
        if (wcslen(text) != 0) {
            wchar_t* hash = wcschr(text, L'#');
            if (hash != 0) {
                text[hash - text] = 0;
                bool r = wcslen(text) != 0;
                return r;
            }
            return true;
        }
    }
    return false;
}
