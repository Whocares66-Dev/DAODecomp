#include "GuiFSCommand.h"
#include "GuiMovie.h"
#include "CRules.h"
#include "ECBase/ECString.h"
#include "gfx/GFxPlayer.h"
#include "WideStringStream.h"

extern CRules* g_rules;

// FUNCTION: 0x00520870
void GuiFSCommand::GetM2DAValueByIndex(GuiMovie* movie, const char* text)
{
    WideStringStream ss;
    unsigned int col;
    int parsedTable;
    int rowIndex;
    {
        int tableId;
        int row;
        ss << text;
        tableId = 0;
        ss.stream >> tableId;
        row = 0;
        ss.stream >> row;
        col = 0;
        ss.stream >> col;
        parsedTable = tableId;
        rowIndex = row;
    }
    ECBase::ECString s;
    GFxValue ret(GFxValue::VT_Null);
    GdaStore* store = g_rules->gdaStore;
    C2DASource* src = store->FindTable(parsedTable);
    if (src != 0) {
        int cellType = -1;
        src->GetCellTypeByIndices(rowIndex, col, &cellType);
        if (cellType == 1) {
            int value = 0;
            src->GetIntByIndices(rowIndex, col, &value);
            ret.SetNumber((double)value);
        } else if (cellType == 2) {
            float value = 0.0f;
            src->GetFloatByIndices(rowIndex, col, &value);
            ret.SetNumber((double)value);
        } else if (cellType == 3) {
            bool b = false;
            src->GetBoolByIndices(rowIndex, col, (unsigned char*)&b);
            ret.SetBoolean(b);
        } else if (cellType == 0 || cellType == 4) {
            src->GetStringByIndices(rowIndex, col, &s);
            ret.SetStringW(s.c_str());
        }
    }
    movie->SetFSCommandReturnValue(ret);
}
