// The verified entry header supplies its own legacy wstring declaration.
#define wstring stl_wstring
#include <list>
#undef wstring
#include "CooldownEntry.h"

void operator delete(void *p) throw();
void _invalid_parameter_noinfo();

__forceinline CooldownEntry::~CooldownEntry()
{
}

#include "CooldownManager.h"

// FUNCTION: 0x0071C0C0
void CooldownManager::DestroyEntries()
{
    for (std::list<CooldownEntry *>::iterator p = known.begin(); p != known.end(); ++p)
    {
        delete *p;
    }
    known.clear();
}
