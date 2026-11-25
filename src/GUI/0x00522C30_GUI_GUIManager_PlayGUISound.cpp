#include "GUI/GUIManager.h"
#include "CRules.h"
#include "GdaStore.h"
#include "C2DASource.h"
#include "SoundManager.h"

extern CRules* g_rules;

// FUNCTION: 0x00522C30
void GUI::GUIManager::PlayGUISound(int row, const ECBase::ECString& column)
{
    if (row < 0 || !g_rules) return;
    GdaStore* store = g_rules->gdaStore;
    if (!store) return;
    C2DASource* table = store->FindTable(0x98);
    if (!table) return;
    ECBase::ECString sound;
    ECBase::ECString& name = const_cast<ECBase::ECString&>(column);
    table->GetStringByRowId(row, name.Trim(L" \t").ToLowerAscii().Crc32(), &sound);
    if (!sound.size()) table->GetStringByRowId(0, name.Trim(L" \t").ToLowerAscii().Crc32(), &sound);
    if (sound.size()) SoundManager::Get()->PlayOneShot(&sound, 0, false, 0);
}
