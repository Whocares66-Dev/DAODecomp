class Command {
public:
    int pad0[5];
    Command(const Command& source);
    void CopyFrom(const Command* source);
};

class ScriptVariableTable {
public:
    void* FindOrCreateVariable(void* name, int type, int create);
};

struct ScriptVariable {
    int pad0[3];
    Command* cmd;
    unsigned char flag;
};

class ScriptBackend {
public:
    void ForScript_SetLocalCommand(void* name, Command* value, int create, bool flag);
};

// FUNCTION: 0x00704020
void ScriptBackend::ForScript_SetLocalCommand(void* name, Command* value, int create, bool flag)
{
    ScriptVariable* var = (ScriptVariable*)((ScriptVariableTable*)this)->FindOrCreateVariable(name, 9, create);
    if (var != 0) {
        if (var->cmd == 0) {
            var->cmd = new Command(*value);
        } else {
            var->cmd->CopyFrom(value);
        }
        if (flag) {
            var->flag = 1;
        }
    }
}
