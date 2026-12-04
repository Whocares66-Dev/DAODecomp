#include "IniFile.h"
#include <new>
#include <windows.h>

// FUNCTION: 0x0048A970
inline __declspec(noinline) IniFile::IniFile() : sections(ListDefault())
{
}

// FUNCTION: 0x0048A9D0
inline __declspec(noinline) IniFile::~IniFile()
{
    Clear();
}

void dao_emit_IniFile_specials(void *mem)
{
    IniFile *p = ::new (mem) IniFile();
    p->~IniFile();
}

template __declspec(noinline) void std::list<ECBase::ECString>::clear();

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

const wchar_t *g_iniUnassigned = L"(UNASSIGNED)"; // 0x00BF4890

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
