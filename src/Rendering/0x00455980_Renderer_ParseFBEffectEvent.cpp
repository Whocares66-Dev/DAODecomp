// Candidate for 0x00455980 Renderer::ParseFBEffectEvent.
#include <wchar.h>

int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);

// FUNCTION: 0x00455980
int __cdecl ParseFBEffectEvent(void* eventName)
{
    if (eventName != 0) {
        if (_wcsicmp((const wchar_t*)eventName, L"start") == 0) return 0;
        if (_wcsicmp((const wchar_t*)eventName, L"stop") == 0) return 1;
        if (_wcsicmp((const wchar_t*)eventName, L"beginframe") == 0) return 2;
        if (_wcsicmp((const wchar_t*)eventName, L"endframe") == 0) return 3;
        if (_wcsicmp((const wchar_t*)eventName, L"staticgeomend") == 0) return 6;
        if (_wcsicmp((const wchar_t*)eventName, L"staticgeomstart") == 0) return 5;
        if (_wcsicmp((const wchar_t*)eventName, L"userdefined") == 0) return 10;
        if (_wcsicmp((const wchar_t*)eventName, L"motiongeometrystart") == 0) return 7;
        if (_wcsicmp((const wchar_t*)eventName, L"motiongeometryend") == 0) return 8;
        if (_wcsicmp((const wchar_t*)eventName, L"distortionmaskend") == 0) return 9;
        if (_wcsicmp((const wchar_t*)eventName, L"staticgeom_end") == 0) return 6;
        if (_wcsicmp((const wchar_t*)eventName, L"staticgeom_start") == 0) return 5;
    }
    return 0xb;
}
