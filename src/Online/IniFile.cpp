#include "IniFile.h"
#include "ListWithDefault.h"

// FUNCTION: 0x0048A970
IniFile::IniFile()
    : sections(ListDefault())
{
}

// FUNCTION: 0x0048A9D0
IniFile::~IniFile()
{
    Clear();
}
