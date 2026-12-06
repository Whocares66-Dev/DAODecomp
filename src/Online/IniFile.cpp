#include "PCH/OnlinePCH.h"
#include "ECBase/ECList.h"
#include "ECBase/ECString.h"
#include "IniFile.h"
#include <windows.h>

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

const wchar_t *g_iniUnassigned = L"(UNASSIGNED)"; // 0x00BF4890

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
