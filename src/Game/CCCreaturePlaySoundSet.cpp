#include "CCCreature.h"
#include "AnimBase.h"
#include "CRules.h"
#include "GdaStore.h"
#include "SoundManager.h"

extern CRules *g_rules;
unsigned __cdecl RandomBelow(unsigned limit);
bool IsLogSuppressed();

// FUNCTION: 0x006B5740
void CCCreature::PlaySoundSet(int entry, float chance, bool force)
{
    int selected = 0;
    ECBase::ECString *name = &soundSetName;
    if (entry == 0x12)
        force = true;

    AnimBase *anim = GetAnimation();
    if ((!force && anim && anim->IsVoicePlaying()) || name->empty())
        return;

    ECBase::ECString tableName;
    ECBase::ECString entriesName;
    ECBase::ECString::Format(&tableName, L"sst_%ls", name->c_str());
    ECBase::ECString::Format(&entriesName, L"sse_%ls", name->c_str());

    CRules *rules = g_rules;
    GdaStore *store = rules->gdaStore;
    C2DASource *table = store->FindTableByName(&tableName);
    if (table)
    {
        int count = 0;
        table->GetIntByRowId(entry, 0x1bd4c5a2, &count);
        if (count > 0)
        {
            rules = g_rules;
            store = rules->gdaStore;
            C2DASource *entriesTable = store->FindTableByName(&entriesName);
            if (entriesTable && entriesTable->GetIntByRowId(entry * 100, 0xd7bb7367, &selected))
            {
                if (count > 1)
                {
                    selected = SoundManager::Get()->PickRandomSoundSetEntry(*name, entry);
                    if (selected <= 0)
                    {
                        ECBase::ECDynArray<int> entries(0u);
                        for (int i = 0; i < count; ++i)
                        {
                            int line = -1;
                            if (entriesTable->GetIntByRowId(entry * 100 + i, 0xd7bb7367, &line))
                                entries.push_back(line);
                        }
                        if (entries.size() == static_cast<unsigned>(count))
                        {
                            SoundManager::Get()->AddSoundSetEntries(*name, entry, &entries);
                            selected = SoundManager::Get()->PickRandomSoundSetEntry(*name, entry);
                        }
                    }
                }
                if (selected > 0)
                {
                    float value = 0.0f;
                    if (chance == 0.0f)
                    {
                        if (!unk969)
                        {
                            C2DASource *settings = g_rules->gdaStore->FindTable(0x8a);
                            if (settings && settings->GetFloatByRowId(entry, 0xa3000ead, &value))
                                chance = value;
                            int scale = 1;
                            settings->GetIntByRowId(entry, 0x6ddd6b8b, &scale);
                            if (scale > 0)
                            {
                                C2DASource *scaleTable = g_rules->gdaStore->FindTable(0x119);
                                if (scaleTable)
                                {
                                    float factor = 1.0f;
                                    if (scaleTable->GetFloatByRowId(count, 0x29f4e2fb, &factor))
                                        chance *= factor;
                                }
                            }
                        }
                        else
                        {
                            chance = 1.0f;
                        }
                    }
                    if (chance > 0.0f)
                    {
                        float random = static_cast<float>(RandomBelow(100) + 1) / 100.0;
                        if (random <= chance)
                            PlaySoundSetVoice(selected, force);
                        else
                            IsLogSuppressed();
                    }
                }
            }
        }
    }
}
