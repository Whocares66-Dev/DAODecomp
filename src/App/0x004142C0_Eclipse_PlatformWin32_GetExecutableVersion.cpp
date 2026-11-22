#include <windows.h>
#include "Eclipse/IPlatform.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)

namespace Eclipse {

}

namespace Eclipse {
class PlatformWin32 : public IPlatform {
public:
    virtual std::wstring GetExecutableVersion();
};
}

// FUNCTION: 0x004142C0
std::wstring Eclipse::PlatformWin32::GetExecutableVersion()
{
    unsigned valueLength;
    wchar_t* volatile versionText;
    wchar_t modulePath[MAX_PATH];
    DWORD infoSize;
    void* info;
    BOOL success;
    unsigned index;
    unsigned translation;

    static ECBase::ECString s_version;
    if (s_version.textref()._Mysize != 0)
        return s_version.textref();
    s_version.Assign(L"1.0");
    GetModuleFileNameW(NULL, modulePath, MAX_PATH);
    DWORD handle;
    infoSize = GetFileVersionInfoSizeW(modulePath, &handle);
    if (infoSize == 0)
        return s_version.textref();
    info = new wchar_t[infoSize];
    success = GetFileVersionInfoW(modulePath, handle, infoSize, info);
    if (success == 0) {
        if (info != 0) {
            operator_delete(info);
        }
        return s_version.textref();
    }
    translation = 0xffffffff;
    unsigned* translations;
    success = VerQueryValueW(info, L"\\VarFileInfo\\Translation", (LPVOID*)&translations, &valueLength);
    if (success != 0) {
        for (index = 0; index < valueLength / sizeof(*translations); ++index) {
            if (LOWORD(translations[index]) == MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_US)) {
                translation = translations[index];
                break;
            }
        }
        if (translation == 0xffffffff && valueLength) {
            translation = *translations;
        }
    }
    {
        ECBase::ECString key;
        ECBase::ECString::Format(&key,
                                 (unsigned short*)L"\\StringFileInfo\\%04X%04X\\FileVersion",
                                 translation & 0xffff, translation >> 16);

        versionText = 0;
        const wchar_t* text = key.textref().heap;
        if (key.textref()._Myres < 8)
            text = key.textref().buffer;
        success = VerQueryValueW(info, text, (LPVOID*)&versionText, &valueLength);
        if (success != 0) {
            s_version.Assign(versionText);
        }
        if (info != 0) {
            operator_delete(info);
        }
    }
    return s_version.textref();
}
