#include <windows.h>

int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);
wchar_t* __cdecl wcstok(wchar_t* string, const wchar_t* delimiters);

class Renderer {
public:
    class FrameBufferEffect {
    public:
        static bool __cdecl ParseRunInstruction(void* filter, void* effect);
    };

    static bool __cdecl FBParseAssignment(const wchar_t* name, void* filter, void* effect);
    static bool __cdecl FBParseCopy(void* filter, void* effect);
    static bool __cdecl FBParseBind(void* filter, void* effect);
    static bool __cdecl FBParseDump(void* filter, void* effect);
    static bool __cdecl FBParseFilterLine(void* effect, void* filter, wchar_t* line);
};

// FUNCTION: 0x00461570
bool __cdecl Renderer::FBParseFilterLine(void* effect, void* filter, wchar_t* line)
{
    static const wchar_t* s_filterLineSeparators;
    wchar_t* token = wcstok(line, s_filterLineSeparators);
    if (token != 0) {
        if (_wcsicmp(token, L"copy") == 0) {
            return FBParseCopy(filter, effect);
        }
        if (_wcsicmp(token, L"bind") == 0) {
            return FBParseBind(filter, effect);
        }
        if (_wcsicmp(token, L"run") == 0) {
            return FrameBufferEffect::ParseRunInstruction(filter, effect);
        }
        if (_wcsicmp(token, L"dump") == 0) {
            return FBParseDump(filter, effect);
        }
        return FBParseAssignment(token, filter, effect);
    }
    return false;
}
