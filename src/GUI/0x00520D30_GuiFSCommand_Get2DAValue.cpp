#include "GuiFSCommand.h"
#include "GuiMovie.h"
#include "CRules.h"
#include "ECBase/ECString.h"
#include "WideStringStream.h"
#include "gfx/GFxPlayer.h"

extern CRules* g_rules;

// FUNCTION: 0x00520D30
void GuiFSCommand::Get2DAValue(GuiMovie* movie, const char* text)
{
    WideStringStream stream;
    stream << text;
    int inputTable;
    {
    int tableId = 0;
    stream.stream >> tableId;
    inputTable = tableId;
    }
    int inputRow;
    {
    union { int rowId; } value;
    value.rowId = 0;
    stream.stream >> value.rowId;
    inputRow = value.rowId;
    }
    int col = 0;
    stream.stream >> (unsigned int&)col;
    ECBase::ECString result;
    GdaStore* store = g_rules->gdaStore;
    C2DASource* table = store->FindTable(inputTable);
    if (table != 0) {
        const int rowId = inputRow;
        int type = -1;
        table->GetCellTypeByRowId(rowId, col, &type);
        if (type == 1) {
            int intVal = 0;
            table->GetIntByRowId(rowId, col, &intVal);
            result.IntToWide(intVal);
        } else if (type == 2) {
            float f = 0.0f;
            table->GetFloatByRowId(rowId, col, &f);
            result.FloatToWide(f);
        } else if (type == 3) {
            unsigned char b = 0;
            table->GetBoolByRowId(rowId, col, &b);
            result.IntToWide(b ? 1 : 0);
        } else if (type == 0 || type == 4) {
            table->GetStringByRowId(rowId, col, &result);
        }
    }
    movie->SetFSCommandReturnValue(GFxValue(result.c_str()));
}
