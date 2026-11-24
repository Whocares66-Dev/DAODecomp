#include "C2DASource.h"  // verified class header (tools/adopt.py)
// CRules.h embeds a partial declaration of the table interface.
#include "CRules.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"


extern CRules* g_rules;

class String {
public:
    unsigned int WideToLongSigned();
};

struct FSReturnValue {
    int type;
    int unk4;
    double value;
};

class GuiMovie {
public:
    void SetFSCommandReturnValue(int value);
};

class GuiFSCommand {
public:
    static void GetNum2DARows(GuiMovie* movie, const char* name);
};

// FUNCTION: 0x0051C4B0
void GuiFSCommand::GetNum2DARows(GuiMovie* movie, const char* name)
{
    ECBase::ECString key(name);
    GdaStore* store = g_rules->gdaStore;
    int count = 0;
    unsigned int tableId = ((String*)&key)->WideToLongSigned();
    C2DASource* table = reinterpret_cast<C2DASource*>(store->FindTable(tableId));
    if (table) {
        // vf14 returns the signed row count in the game binary.
        typedef int (__thiscall *RowCount)(C2DASource*);
        count = (*reinterpret_cast<RowCount**>(table))[0x14 / sizeof(RowCount)](table);
    }
    FSReturnValue ret;
    ret.value = (double)count;
    ret.type = 3;
    movie->SetFSCommandReturnValue((int)&ret);
}
