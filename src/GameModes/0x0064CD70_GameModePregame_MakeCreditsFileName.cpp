#include "GameModePregame.h"
#include "CClientOptions.h"

extern CClientOptions* g_ClientOptions;

__forceinline void ReplaceAllStr(ECBase::ECString& s, const ECBase::ECString& from, const ECBase::ECString& to)
{
    s.ReplaceAll(const_cast<ECBase::ECString*>(&from), const_cast<ECBase::ECString*>(&to));
}

// FUNCTION: 0x0064CD70
ECBase::ECString __cdecl GameModePregame::MakeCreditsFileName(const ECBase::ECString& name)
{
    ECBase::ECString lang(L"");
    if (g_ClientOptions != 0) {
        lang = *g_ClientOptions->attr118.Get();
    }
    ECBase::ECString lower = name.ToLowerAscii();
    ReplaceAllStr(lower, L" ", L"");
    ECBase::ECString result = lower + L"_" + lang + L".cre";
    return result;
}
