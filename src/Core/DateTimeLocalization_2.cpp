#include "ECBase/ECString.h"
#include "Stub.h"
#include "CClientOptions.h"

extern CClientOptions* g_ClientOptions;

namespace DateTimeLocalization {
bool __cdecl ReadColumnForTag(const ECBase::ECString& tag, unsigned int columnHash, void* outString);

// From src/Core/0x0061FCC0_DateTimeLocalization_ReadColumn.cpp
// FUNCTION: 0x0061FCC0
bool __cdecl ReadColumn(unsigned int columnHash, void* outString)
{
    ECBase::ECString tag(L"");
    if (g_ClientOptions != 0)
    {
        Stub* s = (Stub*)((char*)g_ClientOptions + 0x118);
        tag = *(ECBase::ECString*)s->GetAddress_0xC();
    }
    bool ok = ReadColumnForTag(tag, columnHash, outString);
    if (!ok)
    {
        ok = ReadColumnForTag(L"en-us", columnHash, outString);
    }
    return ok;
}
}

// From src/Core/0x006208D0_DateTimeLocalization_FormatDateAndTime.cpp
// FUNCTION: 0x006208D0
namespace DateTimeLocalization {
bool __cdecl ReadColumn(unsigned int columnHash, void* outString);
void __cdecl ApplyDateTimeFormat(unsigned long long time, void* formatInOut);

void __cdecl FormatDateAndTime(unsigned long long time, void* outString)
{
    if (ReadColumn(0x658dcbbf, outString))
    {
        ApplyDateTimeFormat(time, outString);
    }
}
}
