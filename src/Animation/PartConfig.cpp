// The original translation unit of the object 0x007F5C40..0x007F6370: the look-at part settings read from the
// 2DA table 0xE5 and their degree tuning. Its statics follow PartLookAtController's object in .bss (0x00C39098..
// 0x00C39184, right before MapLocation's ECDynArray<MapLocationConnection>::s_default), and its one dynamic
// initializer (0x00AD3590) has its own .CRT$XCU block, apart from LookAt's object (0x006C9E40).

#include "PCH/AnimationPCH.h"
#include "LookAt.h"
#include <math.h>
#include "LookAt/PartConfig.h"
#include "CRules.h"

extern CRules *g_rules;

// FUNCTION: 0x007F5C40
void LookAt::PartConfig::Load(C2DASource *gdaTable, unsigned int rowId)
{
    gdaTable->GetIntByRowId(rowId, 0xe7e6a1ac, &centreRow);
    gdaTable->GetIntByRowId(rowId, 0xbdcc8db6, &upRow);
    gdaTable->GetIntByRowId(rowId, 0x351a7c8, &downRow);
    float *p0 = &minSpeed;
    gdaTable->GetFloatByRowId(rowId, 0xdb26d384, p0);
    float *p1 = &maxSpeed;
    gdaTable->GetFloatByRowId(rowId, 0xb5a85ae, p1);
    float *p2 = &slowCos;
    gdaTable->GetFloatByRowId(rowId, 0xd7c2bef0, p2);
    float *p3 = &fastCos;
    gdaTable->GetFloatByRowId(rowId, 0x2f08bee7, p3);
    float *p4 = &maxAllowedYaw;
    gdaTable->GetFloatByRowId(rowId, 0x7e06fd39, p4);
    float *p5 = &maxAllowedPitch;
    gdaTable->GetFloatByRowId(rowId, 0xdd4f889a, p5);
    float *p6 = &minAnimYaw;
    gdaTable->GetFloatByRowId(rowId, 0x926b199e, p6);
    float *p7 = &maxAnimYaw;
    gdaTable->GetFloatByRowId(rowId, 0xa4877bf, p7);
    float *p8 = &minAnimPitch;
    gdaTable->GetFloatByRowId(rowId, 0xdaf76ae3, p8);
    float *p9 = &maxAnimPitch;
    gdaTable->GetFloatByRowId(rowId, 0xc04d2885, p9);

    const double k = 0.017453279346227646;
    *p0 = (float)(*p0 * k);
    *p1 = (float)(*p1 * k);
    float y = (float)(*p4 * k);
    *p4 = y;
    float p = (float)(*p5 * k);
    *p5 = p;
    float ymin = (float)(*p6 * k);
    *p6 = ymin;
    float ymax = (float)(*p7 * k);
    *p7 = ymax;
    float pmin = (float)(*p8 * k);
    *p8 = pmin;
    float pmax = (float)(*p9 * k);
    *p9 = pmax;
    *p2 = (float)cos((float)((float)(*p2 * k) * 0.5));
    *p3 = (float)cos((float)((float)(*p3 * k) * 0.5));
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
    *p4 = MIN(MAX(y, 0.0f), ymax);
    *p4 = MIN(MAX(*p4, 0.0f), -ymin);
    *p5 = MIN(MAX(p, 0.0f), pmax);
    *p5 = MIN(MAX(*p5, 0.0f), -pmin);
#undef MAX
#undef MIN
}

// From src/Animation/0x007F5FB0_LookAt_ApplyDegreeTuning.cpp
// FUNCTION: 0x007F5FB0
void __cdecl LookAt::ApplyDegreeTuning()
{
    if (LookAt::s_degreeTuningEnabled != 0)
    {
        LookAt::s_partConfigs[0].minSpeed = LookAt::s_limitsRadians[0] * 0.017453279346227646;
        LookAt::s_partConfigs[0].maxSpeed = LookAt::s_limitsRadians[1] * 0.017453279346227646;
        LookAt::s_partConfigs[0].slowCos = cos((float)(LookAt::s_limitsRadians[2] * 0.017453279346227646 * 0.5));
        LookAt::s_partConfigs[0].fastCos = cos((float)(LookAt::s_limitsRadians[3] * 0.017453279346227646 * 0.5));
        LookAt::s_partConfigs[0].maxAllowedYaw = LookAt::s_limitsRadians[4] * 0.017453279346227646;
        LookAt::s_partConfigs[0].maxAllowedPitch = LookAt::s_limitsRadians[5] * 0.017453279346227646;
        LookAt::s_partConfigs[1].minSpeed = LookAt::s_limitsRadians[6] * 0.017453279346227646;
        LookAt::s_partConfigs[1].maxSpeed = LookAt::s_limitsRadians[7] * 0.017453279346227646;
        LookAt::s_partConfigs[1].slowCos = cos((float)(LookAt::s_limitsRadians[8] * 0.017453279346227646 * 0.5));
        LookAt::s_partConfigs[1].fastCos = cos((float)(LookAt::s_limitsRadians[9] * 0.017453279346227646 * 0.5));
        LookAt::s_partConfigs[1].maxAllowedYaw = LookAt::s_limitsRadians[10] * 0.017453279346227646;
        LookAt::s_partConfigs[1].maxAllowedPitch = LookAt::s_limitsRadians[11] * 0.017453279346227646;
        LookAt::s_partConfigs[2].minSpeed = LookAt::s_limitsRadians[12] * 0.017453279346227646;
        LookAt::s_partConfigs[2].maxSpeed = LookAt::s_limitsRadians[13] * 0.017453279346227646;
        LookAt::s_partConfigs[2].slowCos = cos((float)(LookAt::s_limitsRadians[14] * 0.017453279346227646 * 0.5));
        LookAt::s_partConfigs[2].fastCos = cos((float)(LookAt::s_limitsRadians[15] * 0.017453279346227646 * 0.5));
        LookAt::s_partConfigs[2].maxAllowedYaw = LookAt::s_limitsRadians[16] * 0.017453279346227646;
        LookAt::s_partConfigs[2].maxAllowedPitch = LookAt::s_limitsRadians[17] * 0.017453279346227646;
    }
}

// From src/Animation/0x007F6170_LookAt_ComputeLimitsInDegrees.cpp
// FUNCTION: 0x007F6170
void __cdecl LookAt::ComputeLimitsInDegrees()
{
    float t;
    LookAt::s_limitsRadians[0] = (float)(LookAt::s_partConfigs[0].minSpeed * 57.29582595825195);
    LookAt::s_limitsRadians[1] = (float)(LookAt::s_partConfigs[0].maxSpeed * 57.29582595825195);
    t = (float)acos((double)LookAt::s_partConfigs[0].slowCos);
    LookAt::s_limitsRadians[2] = (float)(t * 57.29582595825195 * 2.0);
    t = (float)acos((double)LookAt::s_partConfigs[0].fastCos);
    LookAt::s_limitsRadians[3] = (float)(t * 57.29582595825195 * 2.0);
    LookAt::s_limitsRadians[4] = (float)(LookAt::s_partConfigs[0].maxAllowedYaw * 57.29582595825195);
    LookAt::s_limitsRadians[5] = (float)(LookAt::s_partConfigs[0].maxAllowedPitch * 57.29582595825195);
    LookAt::s_limitsRadians[6] = (float)(LookAt::s_partConfigs[1].minSpeed * 57.29582595825195);
    LookAt::s_limitsRadians[7] = (float)(LookAt::s_partConfigs[1].maxSpeed * 57.29582595825195);
    t = (float)acos((double)LookAt::s_partConfigs[1].slowCos);
    LookAt::s_limitsRadians[8] = (float)(t * 57.29582595825195 * 2.0);
    t = (float)acos((double)LookAt::s_partConfigs[1].fastCos);
    LookAt::s_limitsRadians[9] = (float)(t * 57.29582595825195 * 2.0);
    LookAt::s_limitsRadians[10] = (float)(LookAt::s_partConfigs[1].maxAllowedYaw * 57.29582595825195);
    LookAt::s_limitsRadians[11] = (float)(LookAt::s_partConfigs[1].maxAllowedPitch * 57.29582595825195);
    LookAt::s_limitsRadians[12] = (float)(LookAt::s_partConfigs[2].minSpeed * 57.29582595825195);
    LookAt::s_limitsRadians[13] = (float)(LookAt::s_partConfigs[2].maxSpeed * 57.29582595825195);
    t = (float)acos((double)LookAt::s_partConfigs[2].slowCos);
    LookAt::s_limitsRadians[14] = (float)(t * 57.29582595825195 * 2.0);
    t = (float)acos((double)LookAt::s_partConfigs[2].fastCos);
    LookAt::s_limitsRadians[15] = (float)(t * 57.29582595825195 * 2.0);
    LookAt::s_limitsRadians[16] = (float)(LookAt::s_partConfigs[2].maxAllowedYaw * 57.29582595825195);
    LookAt::s_limitsRadians[17] = (float)(LookAt::s_partConfigs[2].maxAllowedPitch * 57.29582595825195);
}

// From src/Animation/0x007F62F0_LookAt_EnsureConfigsLoaded.cpp
// FUNCTION: 0x007F62F0
void LookAt::EnsureConfigsLoaded()
{
    if (s_configsLoaded == 0)
    {
        C2DASource *gdaTable = reinterpret_cast<C2DASource *>(g_rules->gdaStore->FindTable(0xe5));
        if (gdaTable != 0)
        {
            unsigned int rowId = 0;
            PartConfig *cfg = s_partConfigs;
            int remaining = 3;
            do
            {
                cfg->Load(gdaTable, rowId);
                rowId = rowId + 1;
                cfg = cfg + 1;
                remaining = remaining - 1;
            } while (remaining != 0);
            s_configsLoaded = 1;
        }
        ComputeLimitsInDegrees();
        return;
    }
}

// From src/Animation/0x007F6350_LookAt_GetPartConfig.cpp
// FUNCTION: 0x007F6350
LookAt::PartConfig *__cdecl LookAt::GetPartConfig(int row)
{
    EnsureConfigsLoaded();
    return &s_partConfigs[0] + row;
}

unsigned char LookAt::s_configsLoaded;

unsigned char LookAt::s_degreeTuningEnabled;

#pragma bss_seg(push, ".bss$lim")
float LookAt::s_limitsRadians[18];

#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$prt")
// FUNCTION: 0x00AD3590 `dynamic initializer for 'LookAt::s_partConfigs''
LookAt::PartConfig LookAt::s_partConfigs[3];

#pragma bss_seg(pop)