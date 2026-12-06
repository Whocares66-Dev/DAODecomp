#include "PCH/ResourcesPCH.h"
#include "ECResMan.h"
#include "ECBase/ECString.h"
#include <vector>

extern ECBase::ECString g_emptyString;

// FUNCTION: 0x00AD5210 `dynamic atexit destructor for 'g_resourceSourceSkipNames''
std::vector<ECBase::ECString> g_resourceSourceSkipNames;

// From src/Resources/0x004E6EE0_ECResMan_GetFileExtension.cpp
// FUNCTION: 0x004E6EE0
ECBase::ECString ECResMan::GetFileExtension(ECBase::ECString *path)
{
    int idx = path->rfind(L'.');
    if (idx != -1)
    {
        return path->CheckedSubstring(idx + 1, -1);
    }
    return g_emptyString;
}
