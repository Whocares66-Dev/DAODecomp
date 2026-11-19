namespace ScriptVariableTable {
int DefineSaveStruct();
}

class CCObject {
public:
    static int SaveSchema_ScriptVarTable();
};
// FUNCTION: 0x00695280
int CCObject::SaveSchema_ScriptVarTable()
{
    return ScriptVariableTable::DefineSaveStruct();
}
