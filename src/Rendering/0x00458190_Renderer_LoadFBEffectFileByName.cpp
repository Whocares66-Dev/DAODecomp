#pragma inline_depth(0)
#define __forceinline __declspec(noinline)
#define throw(x)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef __forceinline
#undef throw
extern ECBase::ECString g_emptyString;

class Renderer {
public:
    static void __cdecl ProcessFBEffectRequests();
    static void __cdecl QueueFBEffectRequest(void* owner, void* file, void* effect);
    static void __cdecl LoadFBEffectFileByName(void* fileName);
};

// FUNCTION: 0x00458190
void __cdecl Renderer::LoadFBEffectFileByName(void* fileName)
{
    bool isDefault = ((ECBase::ECString*)fileName)->operator==(g_emptyString);
    ECBase::ECString copy(isDefault ? (const ECBase::ECString&)ECBase::ECString(L"da_init") : *(const ECBase::ECString*)fileName);
    Renderer::QueueFBEffectRequest(0, &copy, &copy);
    Renderer::ProcessFBEffectRequests();
}
