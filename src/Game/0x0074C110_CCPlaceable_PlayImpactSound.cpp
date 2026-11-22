#include "CRules.h"
#include "ECBase/ECString.h"

class String {
public:
    ECBase::ECString ToLowerAscii();
};

class SoundManager {
public:
    static void* Get();
    void PlayOneShot(void* sound, void* ctx, bool flag, unsigned int* p);
};

extern CRules* g_rules;
extern wchar_t DAT_00ADEE0C;

#define DAOH_NOUNION
#define DAOH_HAS_std_wstring
#include <CCPlaceable.h>

#pragma inline_depth(0)
static __forceinline unsigned ImpactMaterialCrc(ECBase::ECString& material)
{
    return ((String*)&material.Trim(&DAT_00ADEE0C))->ToLowerAscii().Crc32();
}

#pragma strict_gs_check(on)
#pragma inline_depth(1)
// FUNCTION: 0x0074C110
void CCPlaceable::PlayImpactSound(int material, int ctx)
{
    ECBase::ECString w80;
    unsigned short app = appearance;
    ECBase::ECString w64;
    ECBase::ECString w48;
    if (g_rules->GetString(0x99, material, 0xb49ca166, &w48)) {
        unsigned int crc = ImpactMaterialCrc(w48);
        if (g_rules->GetString(0x5d, app, crc, &w64)) {
            ((SoundManager*)SoundManager::Get())->PlayOneShot(&w64, (void*)ctx, false, 0);
        }
    }
}
