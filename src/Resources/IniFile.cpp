// IniFile.cpp: the original translation unit 0x004E1280..0x004E29BF
// (separate from TwoDimArrayCache 0x004E1140..0x004E127F and JPGFileAccess 0x004E29C0..0x004E370F;
// shares g_iniUnassigned at 0x00BF4890 and std::basic_streambuf/stringstream at 0x004E1280..0x004E27A0).

#include "PCH/CorePCH.h"
#include "ECBase/ECList.h"
#include "IniFile.h"
#include <windows.h>
#include "IniFileFunctions.h"

const wchar_t *g_iniUnassigned = L"(UNASSIGNED)"; // 0x00BF4890

// The folded body behind several -1 returns (originating from std::basic_streambuf<char>::underflow in this TU);
// MaterialStateBuilderXML2::EndElement also calls it for the cleared sampler id.
// FUNCTION: 0x004E13D0
int __cdecl FUN_004E13D0()
{
    return -1;
}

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

template __declspec(noinline) void std::list<IniSectionEntry>::clear();

// FUNCTION: 0x004E2830
ListDefault Core::ListQueue<ListDefault>::PopFront()
{
    if (!empty())
    {
        ListDefault value = front();
        erase(begin());
        return value;
    }
    return fallback;
}

// FUNCTION: 0x004E2900
void IniFile::Clear()
{
    while (!sections.empty())
    {
        ListDefault section = sections.PopFront();
        section.second.clear();
    }
    sections.clear();
    path.Assign(L"");
}
