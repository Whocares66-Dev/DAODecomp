#include "CCCreature.h"
#include "CCArea.h"
#include "CCItem.h"
#include "CClientExoApp.h"
#include "CCParty.h"
#include "CRules.h"
#include "Equipment.h"

extern CClientExoApp* g_clientExoApp;
extern CRules* g_rules;

// FUNCTION: 0x006A88F0
void CCCreature::ForScript_ScaleEquippedItems(int param_1)
{
    static unsigned int s_materialColumnHashes[8] = { 1 };
    static int s_equipmentSlots[12] = { 0, 1, 2, 4, 5, 6, 7, 9, 10, 11, 12, 13 };
    if ((equippedItemsScaled == 0 || param_1 != 0) && combatantType == 0) {
        if (!g_clientExoApp->GetParty()->IsInParty(CGameObject_data.Get())) {
            equippedItemsScaled = 1;
            unsigned int row = 0;
            CCArea* p = GetArea();
            if (p) row = (unsigned int)p->areaId;
            if ((p != 0 && row != 0) || param_1 > 0) {
                int tmp = -1;
                if (param_1 <= 0) g_rules->GetInt(0xe1, row, 0x39e0446f, &tmp);
                else tmp = param_1;
                unsigned int idx = (unsigned int)(tmp / 3);
                if (idx <= 7) {
                    Equipment* eq = equipment.Get();
                    for (int i = 0; i < 12; ++i) {
                        int slot = s_equipmentSlots[i];
                        CCItem* item = eq->slots.ItemIn(slot);
                        if (item && item->GetShowMaterial()) {
                            unsigned int mrow = (unsigned int)item->materialProgression.Get();
                            if (mrow) {
                                int out = 0;
                                unsigned int col = s_materialColumnHashes[idx];
                                g_rules->GetInt(0xc7, mrow, col, &out);
                                if (out) item->SetMaterialType(out);
                            }
                        }
                    }
                }
            }
        }
    }
}
