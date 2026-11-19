class Command {
public:
    Command(const Command& source);
    int pad0[5];
};

class ScriptVariableTable {
public:
    void* FindVariable(const void* key, unsigned char variableType);
    void* ForScript_GetLocalCommand(const void* key);
};

// FUNCTION: 0x00703170
void* ScriptVariableTable::ForScript_GetLocalCommand(const void* key)
{
    Command* result = 0;
    void* entry = FindVariable(key, 9);
    if (entry != 0) {
        result = new Command(*(Command*)*(void**)((char*)entry + 0xc));
    }
    return result;
}
