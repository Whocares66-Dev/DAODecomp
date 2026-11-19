#include <windows.h>

namespace ECBase {
class ECString {
public:
    void Assign(const wchar_t* s);
};
}

namespace GUI {
class GUIPaperdoll {
public:
    int GetHeroRaceGenderIndex();
    void GetEyeShapeTargets(int shape, ECBase::ECString* outFace, ECBase::ECString* outLashes, float* outWeight);
};
}

// FUNCTION: 0x007FE330
void GUI::GUIPaperdoll::GetEyeShapeTargets(int shape, ECBase::ECString* outFace, ECBase::ECString* outLashes, float* outWeight)
{
    float local_120[24];
    const wchar_t* local_c0[48];

    local_120[0] = 1.0f;
    local_120[1] = 1.0f;
    local_120[2] = 1.0f;
    local_c0[0] = L"UHM_CHM_09a_0";
    local_c0[1] = L"ULM_CHM_09a_0";
    local_120[3] = 0.8f;
    local_c0[2] = L"UHM_CHM_10a_0";
    local_c0[3] = L"ULM_CHM_10a_0";
    local_120[4] = 0.7f;
    local_c0[4] = L"UHM_CHM_11a_0";
    local_120[6] = 0.7f;
    local_c0[5] = L"ULM_CHM_11a_0";
    local_c0[6] = L"UHM_CHM_12a_0";
    local_120[5] = 1.0f;
    local_c0[7] = L"ULM_CHM_12a_0";
    local_c0[8] = L"UHM_CHF_07a_0";
    local_c0[9] = L"ULM_CHF_07a_0";
    local_120[7] = 0.8f;
    local_c0[10] = L"UHM_CHF_08a_0";
    local_c0[11] = L"ULM_CHF_08a_0";
    local_120[8] = 0.6f;
    local_c0[12] = L"UHM_CHF_09a_0";
    local_120[11] = 0.6f;
    local_c0[13] = L"ULM_CHF_09a_0";
    local_120[12] = 0.6f;
    local_c0[14] = L"UHM_CHF_10a_0";
    local_120[14] = 0.6f;
    local_c0[15] = L"ULM_CHF_10a_0";
    local_120[23] = 0.6f;
    local_c0[16] = L"UHM_CDM_02a_0";
    local_c0[17] = L"ULM_CDM_02a_0";
    local_120[9] = 0.8f;
    local_c0[18] = L"UHM_CDM_03a_0";
    local_120[10] = 0.8f;
    local_c0[19] = L"ULM_CDM_03a_0";
    local_120[18] = 0.8f;
    local_c0[20] = L"UHM_CDM_04a_0";
    local_120[21] = 0.8f;
    local_c0[21] = L"ULM_CDM_04a_0";
    local_120[22] = 0.8f;
    local_c0[22] = L"UHM_CDM_05a_0";
    local_c0[23] = L"ULM_CDM_05a_0";
    local_120[13] = 0.7f;
    local_c0[24] = L"UHM_CDF_02a_0";
    local_120[15] = 0.7f;
    local_c0[25] = L"ULM_CDF_02a_0";
    local_120[16] = 0.7f;
    local_c0[26] = L"UHM_CDF_03a_0";
    local_120[17] = 0.7f;
    local_c0[27] = L"ULM_CDF_03a_0";
    local_120[19] = 0.7f;
    local_c0[28] = L"UHM_CDF_04a_0";
    local_120[20] = 0.7f;
    local_c0[29] = L"ULM_CDF_04a_0";
    local_c0[30] = L"UHM_CDF_05a_0";
    local_c0[31] = L"ULM_CDF_05a_0";
    local_c0[32] = L"UHM_CEM_03a_0";
    local_c0[33] = L"ULM_CEM_03a_0";
    local_c0[34] = L"UHM_CEM_04a_0";
    local_c0[35] = L"ULM_CEM_04a_0";
    local_c0[36] = L"UHM_CEM_05a_0";
    local_c0[37] = L"ULM_CEM_05a_0";
    local_c0[38] = L"UHM_CEM_06a_0";
    local_c0[39] = L"ULM_CEM_06a_0";
    local_c0[40] = L"UHM_CEF_02a_0";
    local_c0[41] = L"ULM_CEF_02a_0";
    local_c0[42] = L"UHM_CEF_03a_0";
    local_c0[43] = L"ULM_CEF_03a_0";
    local_c0[44] = L"UHM_CEF_04a_0";
    local_c0[45] = L"ULM_CEF_04a_0";
    local_c0[46] = L"UHM_CEF_05a_0";
    local_c0[47] = L"ULM_CEF_05a_0";

    int iVar1 = GetHeroRaceGenderIndex();
    outFace->Assign(local_c0[(shape + iVar1 * 4) * 2]);

    iVar1 = GetHeroRaceGenderIndex();
    outLashes->Assign(local_c0[(shape + iVar1 * 4) * 2 + 1]);

    iVar1 = GetHeroRaceGenderIndex();
    *outWeight = local_120[shape + iVar1 * 4];
}
