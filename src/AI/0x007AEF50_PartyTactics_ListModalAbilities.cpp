#include "PartyTactics.h"
#include "CCCreatureStats.h"
#include "CCCreature.h"
#include "CClientExoApp.h"
#include "CRules.h"
#include "C2DASource.h"  // verified class header (tools/adopt.py)

extern CRules* g_rules;

// out of line in the exe: std::vector<unsigned int>::size 0x0067D390
template<> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;

// FUNCTION: 0x007AEF50
bool PartyTactics::ListModalAbilities(unsigned int creature, void* out)
{
    bool result = false;
    unsigned int idx;
    CCCreature* obj = g_clientExoApp->GetCreatureById(creature);
    if (obj != 0) {
        CCCreatureStats* stats = obj->stats.Get();
        C2DASource* table = g_rules->gdaStore->FindTable(1);
        if (stats != 0 && table != 0) {
            for (unsigned int slot = 1; slot <= 3; ++slot) {
                ECBase::ECDynArray<unsigned int>* v = (ECBase::ECDynArray<unsigned int>*)stats->GetAbilityVector(slot);
                for (idx = 0; idx < v->size(); ++idx) {
                    unsigned int rowId = (*v)[idx];
                    int c;
                    int d;
                    bool ok1 = table->GetIntByRowId(rowId, 0xacefc4c2, &c);
                    bool ok2 = table->GetIntByRowId(rowId, 0x50a30845, &d);
                    if ((ok1 & ok2) && c == 2 && d != 0) {
                        result = true;
                        if (out == 0) {
                            return true;
                        }
                        unsigned int copy = rowId;
                        ((std::vector<unsigned int>*)out)->push_back(copy);
                    }
                }
            }
        }
    }
    return result;
}
