#include "GameModePartyPicker.h"
#include "CRules.h"
#include "CClientExoApp.h"
#include "CCModule.h"
#include "CCCreature.h"

extern CClientExoApp* g_clientExoApp;
extern CRules* g_rules;
extern ECBase::ECString g_partyPickerName;

// FUNCTION: 0x00767830
void GameModePartyPicker::ReadEntryRows()
{
    ECBase::ECString partyName = g_partyPickerName;
    if (g_clientExoApp->GetModule()) {
        partyName = g_clientExoApp->GetModule()->GetPartyPicker();
    }
    GdaStore* store = g_rules->gdaStore;
    C2DASource* table = store->FindTableByName(&partyName);
    if (!table) {
        return;
    }
    for (unsigned i = 0; i < entries.size(); ++i) {
        StageEntry& entry = entries[i];
        ECBase::ECString rowName;
        ECBase::ECString creatureName(L"");
        int row = 0;
        unsigned creatureId = entry.creature;
        CClientExoApp* app = g_clientExoApp;
        CCCreature* creature = app->GetCreatureById(creatureId);
        if (creature != 0) {
            creatureName = creature->tagText;
        }
        int rowIndex = 0;
        int rowCount = table->vf14();
        if (rowCount > 0) {
            do {
                table->GetStringByRowIndex(rowIndex, 0x88578372, &rowName);
                if (rowName == creatureName) {
                    row = rowIndex;
                    break;
                }
                ++rowIndex;
            } while (rowIndex < table->vf14());
        }
        int value;
        table->GetIntByRowIndex(row, 0xa1a48550, &value);
        entry.addAnimation = value;
        table->GetIntByRowIndex(row, 0xfca8f41d, &value);
        entry.removeAnimation = value;
        table->GetIntByRowIndex(row, 0x50853e6b, &value);
        entry.addSound = value;
        table->GetIntByRowIndex(row, 0xfd7493a7, &value);
        entry.removeSound = value;
    }
}
