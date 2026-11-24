#include "ECBase/ECString.h"


class ScriptVariableTable {
public:
    void* FindOrCreateVariable(void* name, int type, int create);
};

struct ScriptVariable {
    int pad0[3];
    ECBase::ECString* text;
    unsigned char flag;
};

class ScriptBackend : public ScriptVariableTable {
public:
    void ForScript_SetLocalResource(void* name, ECBase::ECString* value, int create, bool flag);
};

// FUNCTION: 0x00704200
void ScriptBackend::ForScript_SetLocalResource(void* name, ECBase::ECString* value, int create, bool flag)
{
    ScriptVariable* v = (ScriptVariable*)FindOrCreateVariable(name, 0xc, create);
    if (v != 0) {
        *v->text = *value;
        if (flag) {
            v->flag = 1;
        }
    }
}
