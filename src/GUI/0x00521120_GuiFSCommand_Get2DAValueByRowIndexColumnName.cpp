#include "GuiFSCommand.h"
#include "GuiMovie.h"
#include "CRules.h"
#include "ECBase/ECString.h"
#include "WideStringStream.h"
#include "gfx/GFxPlayer.h"

extern CRules* g_rules;

// 0x0051C580, a free function (no header declares it yet): the cell at (row, column) as text
void Gui_Get2DACellAsString(C2DASource* table, ECBase::ECString* out, int row, int column);

// the column name's hash, inline: Crc32Wide over the lowered copy's characters
__forceinline unsigned int Hash(const ECBase::ECString& s) { return Crc32Wide(s.c_str(), s.size()); }

// FUNCTION: 0x00521120
void GuiFSCommand::Get2DAValueByRowIndexColumnName(GuiMovie* movie, const char* name)
{
    WideStringStream ss;
    ss << name;
    int tableId = 0;
    ss.stream >> tableId;
    int row = 0;
    ss.stream >> row;
    ECBase::ECString column;
    column.ReadFrom(ss.stream);
    ECBase::ECString result;
    GdaStore* store = g_rules->gdaStore;
    C2DASource* src = store->FindTable(tableId);
    if (src != 0) {
        unsigned int crc = Hash(column.ToLowerAscii());
        int col = src->FindColumn(crc);
        if (col != -1)
            Gui_Get2DACellAsString(src, &result, row, col);
    }
    movie->SetFSCommandReturnValue(GFxValue(result.c_str()));
}
