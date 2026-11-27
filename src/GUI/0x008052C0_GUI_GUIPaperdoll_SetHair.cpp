#include "GUI/GUIPaperdoll.h"
#include "GUI/CharGenMorphConfig.h"

using namespace GUI;

static __forceinline const unsigned int& HairComponent(GUIPaperdoll* doll, unsigned int index)
{
    int race = doll->GetHeroRaceGenderIndex();
    CharGenMorphConfig* __restrict config = CharGenMorphConfig::Get();
    return config->listD0[race][index];
}

static __forceinline void ApplyHairWeight(GUIPaperdoll* doll, unsigned int index, float value,
                                          const ECBase::ECString& part, const ECBase::ECString& parameter)
{
    doll->SetMorphMaterialFloat(part, parameter, HairComponent(doll, index) + 3, value);
}

// FUNCTION: 0x008052C0
void GUI::GUIPaperdoll::SetHair(float value)
{
    unsigned int index = (int)hair;
    if (HairComponent(this, index) > 0)
        ApplyHairWeight(this, index, 0.0f, L"HairM1", L"g_vFacialHairWeights");

    hair = value;
    index = (int)value;
    int race = GetHeroRaceGenderIndex();
    CharGenMorphConfig* config = CharGenMorphConfig::Get();
    ECBase::ECString& name = config->list70[race][index];
    field_0x1E4->names[2] = name;

    if (HairComponent(this, index) > 0)
        ApplyHairWeight(this, index, 1.0f, L"HairM1", L"g_vFacialHairWeights");
    QueueMorphUpdate();
}
