#include "GuiFSCommand.h"
#include "GuiMovie.h"
#include "CRules.h"
#include "ECBase/ECString.h"
#include "WideStringStream.h"
#include "gfx/GFxPlayer.h"

extern CRules* g_rules;

// 0x0051C580, a free function (no header declares it yet): the cell at (row, column) as text
void Gui_Get2DACellAsString(C2DASource* table, ECBase::ECString* out, int row, int column);

// FUNCTION: 0x00520F80
void GuiFSCommand::Get2DAValueByRowIndexColumnHash(GuiMovie* movie, const char* name)
{
    WideStringStream ss;
    ss << name;
    int tableId = 0;
    ss.stream >> tableId;
    int row = 0;
    ss.stream >> row;
    unsigned int columnHash = 0;
    ss.stream >> columnHash;
    ECBase::ECString result;
    GdaStore* store = g_rules->gdaStore;
    C2DASource* src = store->FindTable(tableId);
    if (src != 0) {
        int column = src->FindColumn(columnHash);
        if (column != -1) {
            Gui_Get2DACellAsString(src, &result, row, column);
        }
    }
    movie->SetFSCommandReturnValue(GFxValue(result.c_str()));
}
