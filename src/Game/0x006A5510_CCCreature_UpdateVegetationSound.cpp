#include <xmmintrin.h>

int __cdecl rand();

class Creature;
class C2DASource;
class GdaStore;
class CRules;

namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
};
}

namespace Audio {
unsigned char __cdecl ShouldPlayMovementSound(Creature* creature);
}

class SoundManager {
public:
    static void* Get();
    void PlayOneShot(const float* a, const float* b, bool c, unsigned int* d);
};

class C2DASource {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual bool GetStringByRowId(unsigned int rowId, unsigned int key, std::wstring* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

class CRules {
public:
    int unk0;
    GdaStore* gdaStore;
};

extern CRules* g_rules;

class CCCreature {
public:
    char pad0[0x120];
    float posX;   // 0x120
    float posY;   // 0x124
    float posZ;   // 0x128
    char pad1[0x934 - 0x12C];
    unsigned int field934;   // 0x934
    char pad2[0x9F0 - 0x938];
    __m128 vel9F0;           // 0x9F0
    float unkA00;            // 0xA00

    unsigned int GetVegetationSoundRow();
    void UpdateVegetationSound(const float* position);
};

// FUNCTION: 0x006A5510
void CCCreature::UpdateVegetationSound(const float* position)
{
    if (Audio::ShouldPlayMovementSound((Creature*)this))
    {
        __m128 pos;
        pos.m128_f32[0] = posX;
        pos.m128_f32[1] = posY;
        pos.m128_f32[2] = posZ;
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
                        std::wstring s;
                        bool ok = table->GetStringByRowId(rowId, field934, &s);
                        if (ok)
                        {
                            ((SoundManager*)SoundManager::Get())->PlayOneShot((const float*)&s, (const float*)&pos, false, 0);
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
