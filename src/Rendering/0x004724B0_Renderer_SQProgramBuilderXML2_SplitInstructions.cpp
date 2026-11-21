#include <wchar.h>
#include <string.h>

namespace Renderer {

class SQProgramBuilderXML2 {
public:
    static int __stdcall SplitInstructions(wchar_t* text);
    static int s_instructionLines[0x1000];
};

}

extern "C" wchar_t* __cdecl wcstok(wchar_t* string, const wchar_t* delimiters);

// FUNCTION: 0x004724B0
int __stdcall Renderer::SQProgramBuilderXML2::SplitInstructions(wchar_t* text)
{
    int count = 0;
    wchar_t* tok = wcstok(text, L",");
    if (tok != 0) {
        char* dst = (char*)s_instructionLines;
        do {
            int skip = 0;
            int len = wcslen(tok);
            do {
                if (tok[skip] != L'\t' && tok[skip] != L' ')
                    break;
                skip = skip + 1;
            } while (skip < len);
            len = len - skip;
            if (len != 0 && len * 2 <= 0x200) {
                memset(dst, 0, 0x200);
                memcpy(dst, tok + skip, len * 4);
                count = count + 1;
                dst = dst + 0x400;
            }
            if ((int)dst >= (int)(s_instructionLines + 0x1000))
                return count;
            tok = wcstok(0, L",");
        } while (tok != 0);
    }
    return count;
}


