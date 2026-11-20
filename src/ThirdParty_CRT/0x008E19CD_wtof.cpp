// 0x008E1943 _wtof_l: cdecl, two stack arguments (string, locale)
double __cdecl _wtof_l(const wchar_t* _Str, void* _Locale);

#pragma optimize("s", on)
// FUNCTION: 0x008E19CD
double __cdecl _wtof(const wchar_t* _Str)
{
    return _wtof_l(_Str, 0);
}
#pragma optimize("", on)
