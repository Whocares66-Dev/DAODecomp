#include "CCParty.h"
#include "CCCreature.h"
#include "CCreatureAttribute.h"
#include "CCCreatureStats.h"
#include "CClientExoApp.h"
#include "CRules.h"

extern CRules *g_rules;

template <> void std::_Tree<std::_Tset_traits<int, std::less<int>, std::allocator<int>, false> >::clear();

// FUNCTION: 0x00631F30
void CCParty::UpdateSurvival()
{
    int level;
    float scale;
    int total;
    level = 0;
    total = 0;
    bool hasTrack = false;
    for (unsigned int i = 0; i < activePartyIds.InlineSize(); ++i)
    {
        CCCreature *creature = g_clientExoApp->GetCreatureById(activePartyIds[i]);
        CCCreatureStats *stats = creature->stats.Get();
        if (creature != 0 && !creature->IsDead())
        {
            int skill = 0;
            for (int j = 0; j < 4; ++j)
            {
                if (stats->HasAbility(0x186d6 - j, 3))
                {
                    skill = 4 - j;
                    break;
                }
            }
            if (skill > level)
            {
                level = skill;
            }
            int value = (int)(*creature->attributes.GetValueAddress())[15]->total.Get();
            if (value > total)
            {
                total = value;
            }
            if (!hasTrack && stats->HasAbility(0xfd2, 3))
            {
                hasTrack = true;
            }
        }
    }
    survivalLevel = level;
    survivalSkill.Set(level);
    survivalFlags.hasTrack = hasTrack;
    if (survivalLevel <= 0)
    {
        survivalRangeScaled = 0.0f;
        survivalTotal = -1;
        survivalSet.set.clear();
        survivalFlags.low5 = 0;
        if (!survivalFlags.hasTrack)
        {
            return;
        }
    }
    scale = 0.0f;
    g_rules->GetFloat(0x86, 0x10, 0x45bd822c, &scale);
    C2DASource *table = g_rules->gdaStore->FindTable(0x70);
    int n = survivalLevel;
    unsigned char a, b, c, d, e;
    double range;
    int skillRange;
    int bonusValue;
    if (n <= 0 && survivalFlags.hasTrack)
    {
        int trackRange;
        table->GetIntByRowId(1, 0x81f2a384, &trackRange);
        range = (double)trackRange * scale;
    }
    else
    {
        table->GetIntByRowId(n, 0x81f2a384, &skillRange);
        table->GetIntByRowId(n, 0xafe43727, &bonusValue);
        table->GetBoolByRowId(n, 0x0e855e11, &a);
        table->GetBoolByRowId(n, 0x79e65274, &b);
        table->GetBoolByRowId(n, 0x59cc31ed, &c);
        table->GetBoolByRowId(n, 0xa891ef11, &d);
        table->GetBoolByRowId(n, 0x7d392386, &e);
        range = (double)skillRange * scale;
        survivalTotal = bonusValue + total;
        survivalFlags.low5 = ((e & 1) << 4) | ((d & 1) << 3) | ((c & 1) << 2) | ((b & 1) << 1) | (a & 1);
    }
    survivalRangeScaled = (float)(range / 100.0);
}
