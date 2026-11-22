#include <windows.h>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)

namespace ECBase {

}

namespace GUI {
class GUIPaperdoll {
public:
    int GetHeroRaceGenderIndex();
    void GetNoseShapeTarget(int shape, ECBase::ECString* outName, float* outWeight);
};
}

// FUNCTION: 0x007FE650
void GUI::GUIPaperdoll::GetNoseShapeTarget(int shape, ECBase::ECString* outName, float* outWeight)
{
    float weights[36];
    const wchar_t* names[36];

    weights[0] = 0.8f;
    weights[1] = 0.8f;
    weights[2] = 0.8f;
    weights[3] = 0.8f;
    names[0] = L"UH_CHM_04a_0";
    weights[4] = 1.0f;
    names[1] = L"UH_CHM_02a_0";
    weights[5] = 1.0f;
    names[2] = L"UH_CHM_01a_0";
    names[3] = L"UH_CHM_03a_0";
    weights[6] = 0.9f;
    names[4] = L"UH_CHM_05a_0";
    names[5] = L"UH_CHM_06a_0";
    weights[7] = 0.7f;
    names[6] = L"UH_CHF_02a_0";
    weights[9] = 0.7f;
    names[7] = L"UH_CHF_04a_0";
    names[8] = L"UH_CHF_01a_0";
    weights[8] = 0.8f;
    names[9] = L"UH_CHF_03a_0";
    names[10] = 0;
    weights[0xc] = 0.6f;
    names[11] = 0;
    weights[0xe] = 0.6f;
    names[12] = L"UH_CDM_04a_0";
    names[13] = L"UH_CDM_03a_0";
    weights[0xd] = 0.8f;
    names[14] = L"UH_CDM_08a_0";
    names[15] = L"UH_CDM_09a_0";
    weights[0xf] = 0.7f;
    names[16] = L"UH_CDM_01a_0";
    weights[0x11] = 0.7f;
    names[17] = L"UH_CDM_02a_0";
    names[18] = L"UH_CDF_06a_0";
    weights[0x10] = 1.0f;
    names[19] = L"UH_CDF_03a_0";
    names[20] = L"UH_CDF_05a_0";
    weights[0x12] = 0.1f;
    names[21] = L"UH_CDF_01a_0";
    names[22] = L"UH_CDF_01a_0";
    names[23] = L"UH_CDF_04a_0";
    weights[0x13] = 0.6f;
    names[24] = L"UH_CEM_04a_0";
    names[25] = L"UH_CEM_03a_0";
    weights[0x14] = 0.5f;
    names[26] = L"UH_CEM_05a_0";
    weights[0x16] = 0.5f;
    names[27] = L"UH_CEM_02a_0";
    names[28] = L"UH_CEM_01a_0";
    weights[0x15] = 0.7f;
    names[29] = 0;
    weights[0x18] = 0.7f;
    names[30] = L"UH_CEF_03a_0";
    names[31] = L"UH_CEF_02a_0";
    weights[0x17] = 0.6f;
    names[32] = L"UH_CEF_06a_0";
    weights[0x1c] = 0.6f;
    names[33] = L"UH_CEF_01a_0";
    names[34] = L"UH_CEF_04a_0";
    names[35] = L"UH_CEF_05a_0";
    *(int*)&weights[10] = 0;
    *(int*)&weights[0xb] = 0;
    weights[0x19] = 0.8f;
    weights[0x1a] = 0.8f;
    *(volatile int*)&weights[0x1d] = 0;
    weights[0x1b] = 0.8f;
    weights[0x1e] = 0.6f;
    weights[0x1f] = 0.7f;
    ((volatile float*)weights)[0x20] = 0.7f;
    ((volatile float*)weights)[0x21] = 0.8f;
    weights[0x22] = 0.8f;
    weights[0x23] = 0.8f;

    int iVar1 = GetHeroRaceGenderIndex();
    outName->Assign(names[shape + iVar1 * 6]);
    iVar1 = GetHeroRaceGenderIndex();
    *outWeight = weights[shape + iVar1 * 6];
}

