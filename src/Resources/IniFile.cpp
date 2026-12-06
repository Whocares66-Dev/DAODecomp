// IniFile.cpp: the original translation unit 0x004E1BF0..0x004E1DF0
// (separate from TwoDimArrayCache 0x004E1140..0x004E13DF: IniFile methods are Pass-1
// functions after a 2 KB gap that emitted before TwoDimArrayCache's Pass-15 methods when combined).

#include "PCH/ResourcesPCH.h"
#include "IniFile.h"
#include <windows.h>

extern const wchar_t *g_iniUnassigned; // 0x00BF4890

// FUNCTION: 0x004E1BF0
bool IniFile::ReadIniString(ECBase::ECString &out, const ECBase::ECString &file, const ECBase::ECString &section,
                            const ECBase::ECString &key)
{
    wchar_t buffer[256];
    DWORD length = GetPrivateProfileStringW(section.c_str(), key.c_str(), L"", buffer, 0x200, file.c_str());
    if (length == 0xFF || length == 0xFE)
    {
        return false;
    }
    out.Assign(buffer);
    if (out == g_iniUnassigned)
    {
        out.Assign(L"");
    }
    return length > 0;
}

// FUNCTION: 0x004E1CD0
bool IniFile::WriteIniString(const ECBase::ECString &value, const ECBase::ECString &file,
                             const ECBase::ECString &section, const ECBase::ECString &key)
{
    const wchar_t *text = g_iniUnassigned;
    if (!value.empty())
    {
        text = value.c_str();
    }
    return WritePrivateProfileStringW(section.c_str(), key.c_str(), text, file.c_str()) != 0;
}
