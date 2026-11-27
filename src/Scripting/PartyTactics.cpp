#include "PartyTactics.h"

typedef ECBase::ECDynArray<SmartData::Attribute<int> > PresetIds;

template<> void std::vector<SmartData::Attribute<int> >::push_back(const SmartData::Attribute<int>&);

// FUNCTION: 0x007ADAB0
int PartyTactics::GetPresetId()
{
    int result = 0;
    do {
        if (presetType.Get() != 2) break;
        if (dirty.Get()) break;
        if (presetIndex.Get() < 0) break;
        PresetIds* ids = presetIdList.GetValueAddress();
        int count = ids->size();
        if (presetIndex.Get() >= count) break;
        result = static_cast<SmartData::Attribute<int>*>(ids->GetAt(presetIndex.Get()))->Get();
    } while (0);
    return result;
}

// FUNCTION: 0x007AF4E0
void PartyTactics::AddPresetId(int presetId)
{
    SmartData::Attribute<int> attribute(presetId);
    PresetIds* ids = presetIdList.GetValueAddress();
    if (ids->IndexOf(attribute) == -1) {
        ids->push_back(attribute);
    }
}
