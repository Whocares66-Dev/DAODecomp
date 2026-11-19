namespace std {
struct wstring {
    wstring& operator=(const wstring& other);
};
}

class Stub {
public:
    static bool ReturnFalse();
};

class ScriptVariable {
public:
    int pad0[3];
    std::wstring* text;
    unsigned char flag10;
};

class ScriptVariableTable {
public:
    void* FindOrCreateVariable(void* name, int type, int create);
};

class ScriptBackend {
public:
    void ForScript_SetLocalString(void* name, std::wstring* value, int create, bool flag);
};

// FUNCTION: 0x00703E30
void ScriptBackend::ForScript_SetLocalString(void* name, std::wstring* value, int create, bool flag)
{
    ScriptVariable* var = (ScriptVariable*)reinterpret_cast<ScriptVariableTable*>(this)->FindOrCreateVariable(name, 3, create);
    if (var != 0) {
        *var->text = *value;
        if (flag) {
            var->flag10 = 1;
        }
    } else {
        Stub::ReturnFalse();
    }
}
