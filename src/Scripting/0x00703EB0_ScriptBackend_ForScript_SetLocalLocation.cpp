#include <xmmintrin.h>

void* operator new(unsigned int size);

class ScriptVariableTable {
public:
    void* FindOrCreateVariable(void* name, int type, int create);
};

__declspec(align(16)) struct ScriptLoc {
    union { __m128 v0; float f0[4]; };
    union { __m128 v1; float f1[4]; };
    int tag;
    ScriptLoc() {}
    ScriptLoc(const ScriptLoc& o) {
        f0[0] = o.f0[0];
        f0[1] = o.f0[1];
        f0[2] = o.f0[2];
        f1[0] = o.f1[0];
        f1[1] = o.f1[1];
        f1[2] = o.f1[2];
        tag = o.tag;
    }
};

struct ScriptVarRec {
    int pad0[3];
    ScriptLoc* loc;
    char flag;
};

class ScriptBackend {
public:
    int pad0[1];
    union {
        wchar_t* ptr;
        wchar_t buf[8];
    } u;
    unsigned int size;
    unsigned int res;
    void ForScript_SetLocalLocation(void* name, ScriptLoc* value, int create, bool flag);
};

// FUNCTION: 0x00703EB0
void ScriptBackend::ForScript_SetLocalLocation(void* name, ScriptLoc* value, int create, bool flag)
{
    ScriptVarRec* rec = (ScriptVarRec*)((ScriptVariableTable*)this)->FindOrCreateVariable(name, 5, create);
    if (rec != 0) {
        ScriptLoc* cur = rec->loc;
        if (cur == 0) {
            rec->loc = new ScriptLoc(*value);
        } else {
            *(__m128*)&cur->v0 = *(__m128*)&value->v0;
            *(__m128*)&cur->v1 = *(__m128*)&value->v1;
            cur->tag = value->tag;
        }
        if (flag) {
            rec->flag = 1;
        }
    }
}
