class CScriptEvent {
public:
    char pad0[0x50];
    CScriptEvent(const CScriptEvent& source);
    CScriptEvent& operator=(const CScriptEvent& source);
};

class ScriptVariableTable {
public:
    void* FindOrCreateVariable(void* name, int type, int create);
};

struct ScriptVariable {
    int unk0;
    int unk4;
    int unk8;
    CScriptEvent* event;
    bool flag;
};

class ScriptBackend {
public:
    void ForScript_SetLocalEvent(void* name, const CScriptEvent* value, int create, bool flag);
};

// FUNCTION: 0x00703F80
void ScriptBackend::ForScript_SetLocalEvent(void* name, const CScriptEvent* value, int create, bool flag)
{
    ScriptVariable* var = (ScriptVariable*)((ScriptVariableTable*)this)->FindOrCreateVariable(name, 8, create);
    if (var != 0) {
        if (var->event == 0) {
            var->event = new CScriptEvent(*value);
        } else {
            *var->event = *value;
        }
        if (flag) {
            var->flag = true;
        }
    }
}
