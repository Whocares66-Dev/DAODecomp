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
