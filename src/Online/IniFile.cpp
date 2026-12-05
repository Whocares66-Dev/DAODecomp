#include "PCH/OnlinePCH.h"
#include "ECBase/ECList.h"
#include "ECBase/ECString.h"

template <> inline __declspec(noinline) ECBase::ECList<ECBase::ECString>::~ECList()
{
}

#include "IniFile.h"
#include <windows.h>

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
