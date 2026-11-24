#include "ECBase/ECString.h"


struct Stub {
    void* GetAddress_0xC();
};

struct CClientOptions {
    char pad0[0x118];
};

extern CClientOptions* g_ClientOptions;

namespace DateTimeLocalization {
bool __cdecl ReadColumnForTag(const ECBase::ECString& tag, unsigned int columnHash, void* outString);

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
