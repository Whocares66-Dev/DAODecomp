// The original translation unit of the object 0x007F5C40..0x007F6370: the look-at part settings read from the
// 2DA table 0xE5 and their degree tuning. Its statics follow PartLookAtController's object in .bss (0x00C39098..
// 0x00C39184, right before MapLocation's ECDynArray<MapLocationConnection>::s_default), and its one dynamic
// initializer (0x00AD3590) has its own .CRT$XCU block, apart from LookAt's object (0x006C9E40).

#include "PCH/GamePCH.h"
#include "CClientExoApp.h"
#include "LookAt.h"

extern CRules *g_rules;

// FUNCTION: 0x007F5C40
void LookAt::PartConfig::Load(C2DASource *gdaTable, unsigned int rowId)
{
    gdaTable->GetIntByRowId(rowId, 0xe7e6a1ac, &centreRow);
    gdaTable->GetIntByRowId(rowId, 0xbdcc8db6, &upRow);
    gdaTable->GetIntByRowId(rowId, 0x351a7c8, &downRow);
    gdaTable->GetFloatByRowId(rowId, 0xdb26d384, &minSpeed);
    gdaTable->GetFloatByRowId(rowId, 0xb5a85ae, &maxSpeed);
    gdaTable->GetFloatByRowId(rowId, 0xd7c2bef0, &slowCos);
    gdaTable->GetFloatByRowId(rowId, 0x2f08bee7, &fastCos);
    gdaTable->GetFloatByRowId(rowId, 0x7e06fd39, &maxAllowedYaw);
    gdaTable->GetFloatByRowId(rowId, 0xdd4f889a, &maxAllowedPitch);
    gdaTable->GetFloatByRowId(rowId, 0x926b199e, &minAnimYaw);
    gdaTable->GetFloatByRowId(rowId, 0xa4877bf, &maxAnimYaw);
    gdaTable->GetFloatByRowId(rowId, 0xdaf76ae3, &minAnimPitch);
    gdaTable->GetFloatByRowId(rowId, 0xc04d2885, &maxAnimPitch);

    const double kRadiansPerDegree = 3.14159f / 180.0f;
    minSpeed *= kRadiansPerDegree;
    maxSpeed *= kRadiansPerDegree;
    maxAllowedYaw *= kRadiansPerDegree;
    maxAllowedPitch *= kRadiansPerDegree;
    minAnimYaw *= kRadiansPerDegree;
    maxAnimYaw *= kRadiansPerDegree;
    minAnimPitch *= kRadiansPerDegree;
    maxAnimPitch *= kRadiansPerDegree;
    slowCos *= kRadiansPerDegree;
    fastCos *= kRadiansPerDegree;
    slowCos = cosf(slowCos * 0.5);
    fastCos = cosf(fastCos * 0.5);

    maxAllowedYaw = min(max(maxAllowedYaw, 0.0f), maxAnimYaw);
    maxAllowedYaw = min(max(maxAllowedYaw, 0.0f), -minAnimYaw);
    maxAllowedPitch = min(max(maxAllowedPitch, 0.0f), maxAnimPitch);
    maxAllowedPitch = min(max(maxAllowedPitch, 0.0f), -minAnimPitch);
}

static __forceinline void ApplyDegreeTuningToPart(LookAt::PartConfig &config, const float *degrees)
{
    const double kRadiansPerDegree = 3.14159f / 180.0f;
    config.minSpeed = degrees[0] * kRadiansPerDegree;
    config.maxSpeed = degrees[1] * kRadiansPerDegree;
    config.slowCos = cosf(degrees[2] * kRadiansPerDegree * 0.5);
    config.fastCos = cosf(degrees[3] * kRadiansPerDegree * 0.5);
    config.maxAllowedYaw = degrees[4] * kRadiansPerDegree;
    config.maxAllowedPitch = degrees[5] * kRadiansPerDegree;
}

// FUNCTION: 0x007F5FB0
void __cdecl LookAt::ApplyDegreeTuning()
{
    if (s_degreeTuningEnabled != 0)
    {
        ApplyDegreeTuningToPart(s_partConfigs[0], &s_limitsRadians[0]);
        ApplyDegreeTuningToPart(s_partConfigs[1], &s_limitsRadians[6]);
        ApplyDegreeTuningToPart(s_partConfigs[2], &s_limitsRadians[12]);
    }
}

static __forceinline void ComputePartLimitsInDegrees(const LookAt::PartConfig &config, float *degrees)
{
    const double kDegreesPerRadian = 180.0f / 3.14159f;
    degrees[0] = config.minSpeed * kDegreesPerRadian;
    degrees[1] = config.maxSpeed * kDegreesPerRadian;
    degrees[2] = acosf(config.slowCos) * kDegreesPerRadian * 2.0;
    degrees[3] = acosf(config.fastCos) * kDegreesPerRadian * 2.0;
    degrees[4] = config.maxAllowedYaw * kDegreesPerRadian;
    degrees[5] = config.maxAllowedPitch * kDegreesPerRadian;
}

// FUNCTION: 0x007F6170
void __cdecl LookAt::ComputeLimitsInDegrees()
{
    ComputePartLimitsInDegrees(s_partConfigs[0], &s_limitsRadians[0]);
    ComputePartLimitsInDegrees(s_partConfigs[1], &s_limitsRadians[6]);
    ComputePartLimitsInDegrees(s_partConfigs[2], &s_limitsRadians[12]);
}

// FUNCTION: 0x007F62F0
void LookAt::EnsureConfigsLoaded()
{
    if (s_configsLoaded == 0)
    {
        C2DASource *gdaTable = g_rules->gdaStore->FindTable(0xe5);
        if (gdaTable != 0)
        {
            for (unsigned int row = 0; row < 3; ++row)
                s_partConfigs[row].Load(gdaTable, row);
            s_configsLoaded = 1;
        }
        ComputeLimitsInDegrees();
    }
}

// FUNCTION: 0x007F6350
LookAt::PartConfig *__cdecl LookAt::GetPartConfig(int row)
{
    EnsureConfigsLoaded();
    return &s_partConfigs[row];
}

unsigned char LookAt::s_configsLoaded = 0;

unsigned char LookAt::s_degreeTuningEnabled = 0;

float LookAt::s_limitsRadians[18];

// FUNCTION: 0x00AD3590 `dynamic initializer for 'LookAt::s_partConfigs''
LookAt::PartConfig LookAt::s_partConfigs[3];