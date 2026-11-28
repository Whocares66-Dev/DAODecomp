namespace std
{
struct wstring
{
    wstring();
    wstring(const wstring &o);
    ~wstring();
    wstring &operator=(const wstring &other);
    int pad[7];
};
} // namespace std

class ScriptLoc;
class CScriptEvent;
class Command;
class CGameEffect;

class ScriptVariable
{
  public:
    int unk0;
    int unk4;
    int type;
    int unkC;
    int flag;
};

namespace ECBase
{
template <class T> class ECDynArray
{
  public:
    unsigned int GetSize();
    int pad0;
    T *begin;
    T *end;
    int padC;
    static T s_default;
};
} // namespace ECBase

class ScriptVariableTable
{
  public:
    int ForScript_GetLocalInt(const void *key);
    float ForScript_GetLocalFloat(const void *key);
    std::wstring ForScript_GetLocalString(const void *key);
    int ForScript_GetLocalObject(const void *key);
    ScriptLoc *ForScript_GetLocalLocation(const void *key);
    unsigned int ForScript_GetLocalPlayer(const void *key);
    CScriptEvent *ForScript_GetLocalEvent(const void *key);
    Command *ForScript_GetLocalCommand(const void *key);
    CGameEffect *ForScript_GetLocalEffect(const void *key);
    void *ForScript_GetLocalItemProperty(const void *name);
    std::wstring ForScript_GetLocalResource(const void *key);

    void ForScript_SetLocalInt(const void *key, int value, int create, int flag);
    void ForScript_SetLocalFloat(const void *key, float value, int create, int flag);
    void ForScript_SetLocalString(void *name, const std::wstring &value, int create, int flag);
    void ForScript_SetLocalObject(void *name, int value, int create, int flag);
    void ForScript_SetLocalLocation(void *name, ScriptLoc *value, int create, int flag);
    void ForScript_SetLocalPlayer(void *key, unsigned int value, int create, int flag);
    void ForScript_SetLocalEvent(void *name, CScriptEvent *value, int create, int flag);
    void ForScript_SetLocalCommand(void *name, Command *value, int create, int flag);
    void ForScript_SetLocalEffect(void *name, CGameEffect *value, int create, int flag);
    void ForScript_SetLocalItemProperty(void *name, void *value, int create, unsigned char flag);
    void ForScript_SetLocalResource(void *name, const std::wstring &value, int create, int flag);
};

class ScriptVarTable
{
  public:
    void CopyFrom(void *source);
};

// FUNCTION: 0x00705760
void ScriptVarTable::CopyFrom(void *source)
{
    ECBase::ECDynArray<ScriptVariable> *bucket = (ECBase::ECDynArray<ScriptVariable> *)source;
    ScriptVariableTable *dst = (ScriptVariableTable *)this;
    ScriptVariableTable *src = (ScriptVariableTable *)source;
    int buckets = 13;
    int one = 1;
    do
    {
        source = (void *)0;
        if (bucket->GetSize() > 0)
        {
            int off = 0;
            do
            {
                const ScriptVariable *__restrict elem;
                if (bucket->begin == 0 ||
                    (unsigned int)*(void *volatile *)&source >= (unsigned int)((bucket->end - bucket->begin)))
                {
                    elem = &ECBase::ECDynArray<ScriptVariable>::s_default;
                }
                else
                {
                    elem = (ScriptVariable *)((char *)*(ScriptVariable *volatile *)&bucket->begin + off);
                }
                ScriptVariable var;
                int lo = elem->unk0;
                int hi = elem->unk4;
                var.unk0 = lo;
                var.type = elem->type;
                unsigned typeByte = (unsigned char)var.type;
                var.unk4 = hi;
                var.unkC = elem->unkC;
                var.flag = elem->flag;
                switch (typeByte)
                {
                case 1:
                    dst->ForScript_SetLocalInt(&var, src->ForScript_GetLocalInt(&var), one, var.flag);
                    break;
                case 2:
                    dst->ForScript_SetLocalFloat(&var, src->ForScript_GetLocalFloat(&var), one, var.flag);
                    break;
                case 3: {
                    dst->ForScript_SetLocalString(&var, src->ForScript_GetLocalString(&var), one, var.flag);
                    break;
                }
                case 4:
                    dst->ForScript_SetLocalObject(&var, src->ForScript_GetLocalObject(&var), one, var.flag);
                    break;
                case 5:
                    dst->ForScript_SetLocalLocation(&var, src->ForScript_GetLocalLocation(&var), one, var.flag);
                    break;
                case 6:
                    dst->ForScript_SetLocalPlayer(&var, src->ForScript_GetLocalPlayer(&var), one, var.flag);
                    break;
                case 8:
                    dst->ForScript_SetLocalEvent(&var, src->ForScript_GetLocalEvent(&var), one, var.flag);
                    break;
                case 9:
                    dst->ForScript_SetLocalCommand(&var, src->ForScript_GetLocalCommand(&var), one, var.flag);
                    break;
                case 10:
                    dst->ForScript_SetLocalEffect(&var, src->ForScript_GetLocalEffect(&var), one, var.flag);
                    break;
                case 11:
                    dst->ForScript_SetLocalItemProperty(&var, src->ForScript_GetLocalItemProperty(&var), one,
                                                        (unsigned char)var.flag);
                    break;
                case 12: {
                    dst->ForScript_SetLocalResource(&var, src->ForScript_GetLocalResource(&var), one, var.flag);
                    break;
                }
                }
                source = (void *)((unsigned int)source + one);
                off += 20;
            } while ((unsigned int)source < bucket->GetSize());
        }
        bucket = bucket + 1;
    } while ((buckets -= one) != 0);
}
