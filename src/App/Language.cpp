#include <windows.h>
#include "Language.h"
using ECBase::ECString;

// FUNCTION: 0x00402270
ECBase::ECString __stdcall Language::ReadInstalledCode()
{
    ECBase::ECString result;
    HKEY key;
    DWORD len = 0x100;
    DWORD type = 1;
    wchar_t value[256];
    if (RegOpenKeyExW((HKEY)0x80000002, L"SOFTWARE\\BioWare\\Dragon Age", 0, 1, &key) == 0)
    {
        LONG q = RegQueryValueExW(key, L"Language", 0, &type, (LPBYTE)value, &len);
        RegCloseKey(key);
        if (q == 0 && len - 1 <= 0xff)
        {
            result.Assign(value);
        }
    }
    return result;
}

// FUNCTION: 0x00402390
ECString __stdcall Language::CodeToLocaleName(const ECString &languageCode)
{
    ECString result;
    ECString &code = const_cast<ECString &>(languageCode);
    if (code.EqualsNoCase(L"en"))
        result = "en-us";
    else if (code.EqualsNoCase(L"fr"))
        result = "fr-fr";
    else if (code.EqualsNoCase(L"de"))
        result = "de-de";
    else if (code.EqualsNoCase(L"it"))
        result = "it-it";
    else if (code.EqualsNoCase(L"es"))
        result = "es-es";
    else if (code.EqualsNoCase(L"cz"))
        result = "cs-cz";
    else if (code.EqualsNoCase(L"hu"))
        result = "hu-hu";
    else if (code.EqualsNoCase(L"pl"))
        result = "pl-pl";
    else if (code.EqualsNoCase(L"ru"))
        result = "ru-ru";
    return result;
}
