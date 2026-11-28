#include "IniFile.h"

// FUNCTION: 0x0048A970
IniFile::IniFile() : sections(ListDefault())
{
}

// FUNCTION: 0x0048A9D0
IniFile::~IniFile()
{
    Clear();
}

template <> void std::list<ECBase::ECString>::clear();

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
