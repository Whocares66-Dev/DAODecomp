#include "SoundManager.h"
#include "CRules.h"
#include "GdaStore.h"
#include "C2DASource.h"

extern CRules* g_rules;

// GetStringByRowId and AppendTableCellPath share SoundManager's object in the exe. Compiled together, the caller
// knows GetStringByRowId ignores `this` and loads its arguments in the original's order (out_paths after `this`).

// FUNCTION: 0x005B6BA0
bool SoundManager::GetStringByRowId(int tableId, int rowId, int columnId, ECBase::ECString* out)
{
    GdaStore* store = g_rules->gdaStore;
    C2DASource* table = store->FindTable(tableId);
    if (table && rowId >= 0) {
        return table->GetStringByRowId(rowId, columnId, out);
    }
    return false;
}

// FUNCTION: 0x005B8BB0
void SoundManager::AppendTableCellPath(unsigned int table, unsigned int row, unsigned int column,
                                       std::vector<ECBase::ECString>* paths)
{
    ECBase::ECString s;
    if (GetStringByRowId(table, row, column, &s) == 1) {
        paths->push_back(s);
    }
}
