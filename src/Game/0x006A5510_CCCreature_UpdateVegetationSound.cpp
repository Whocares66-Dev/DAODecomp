#include "SoundManager.h"
#include "CCCreature.h"
#include <xmmintrin.h>
#include "CRules.h"  // verified class header (tools/adopt.py)

int __cdecl rand();

namespace Audio {
unsigned char __cdecl ShouldPlayMovementSound(CCCreature* creature);  // 0x007C4A80 (no header yet)
}

extern CRules* g_rules;

// FUNCTION: 0x006A5510
void CCCreature::UpdateVegetationSound(const float* position)
{
    if (Audio::ShouldPlayMovementSound(this))
    {
        __m128 pos;
        pos.m128_f32[0] = this->position.x;
        pos.m128_f32[1] = this->position.y;
        pos.m128_f32[2] = this->position.z;
        if (position != 0)
        {
            pos = *(const __m128*)position;
        }
        {
            __m128 diff = _mm_sub_ps(vel9F0, pos);
            float dist = diff.m128_f32[0] * diff.m128_f32[0] + diff.m128_f32[1] * diff.m128_f32[1] + diff.m128_f32[2] * diff.m128_f32[2];
            if (dist > unkA00)
            {
                unsigned int rowId = GetVegetationSoundRow();
                if (0 < (int)rowId && g_rules != 0)
                {
                    GdaStore* gda = g_rules->gdaStore;
                    C2DASource* table = gda->FindTable(0x9b);
                    if (table != 0)
                    {
                        ECBase::ECString s;
                        bool ok = table->GetStringByRowId(rowId, field934, &s);
                        if (ok)
                        {
                            SoundManager::Get()->PlayOneShot(&s, &pos, false, 0);
                        }
                        vel9F0 = pos;
                        int r = rand() % 100;
                        unkA00 = (float)((double)r * 0.004f + 0.8f);
                    }
                }
            }
        }
    }
}