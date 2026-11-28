// The concatenation callee uses thiscall, although the library labels it
// std::operator+.
extern const wchar_t DAT_00AF029C[];
namespace std
{
class wstring
{
  public:
    int allocator;
    wchar_t buf[8];
    unsigned size;
    int capacity;
    wstring();
    wstring(const wchar_t *s);
    ~wstring();
    void operator=(const wstring &other);
    unsigned FUN_004C1090(const wchar_t *chars, unsigned pos);
    unsigned FUN_004C10C0(const wchar_t *chars, unsigned pos);
    wstring substr(unsigned pos, unsigned count) const;
};

} // namespace std

namespace ECBase
{
class ECString : public std::wstring
{
  public:
    std::wstring operator+(const wchar_t *b) const;
    void Assign(const wchar_t *value);
};
} // namespace ECBase

namespace ECResMan
{
class ResMan
{
  public:
    bool HasResource(const std::wstring &name);
};
ResMan *__cdecl Manager();
} // namespace ECResMan

class ScriptVariableTable
{
  public:
    void ForScript_SetLocalString(void *name, std::wstring *value, int create, bool flag);
};

class CCModule
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void *ReturnThis();
};

class CCPlayer
{
  public:
    int pad0[0x5c / 4];
    unsigned controlledId;
};

class CClientExoApp
{
  public:
    int pad0[0xd0 / 4];
    CCPlayer *player;
    CCModule *GetModule();
};

class CVirtualMachine
{
  public:
    int RunScript(const std::wstring &name, unsigned id, int flag, int arg);
};

extern CClientExoApp *g_clientExoApp;
extern CVirtualMachine *g_pVirtualMachine;

class Console
{
  public:
    static void *__cdecl Command_RunScript(void *commandLine);
};

// FUNCTION: 0x006D8130
void *__cdecl Console::Command_RunScript(void *commandLine)
{

    if (g_clientExoApp == 0 || g_clientExoApp->player == 0)
        goto fail;
    if (g_clientExoApp->GetModule() == 0)
        goto fail;
    if (g_clientExoApp->GetModule()->ReturnThis() == 0)
        goto fail;
    if ((char *)g_clientExoApp->GetModule()->ReturnThis() + 0x394 == 0)
        goto fail;
    {
        std::wstring cmd = std::wstring((const wchar_t *)commandLine);
        std::wstring script;
        unsigned pos1 = cmd.FUN_004C1090(DAT_00AF029C, 0);
        if (pos1 != 0xffffffff)
        {
            script = cmd.substr(0, pos1);
        }
        else
        {
            script = cmd;
        }
        bool missing = !ECResMan::Manager()->HasResource(((const ECBase::ECString &)script) + L".ncs");
        if (missing)
        {
            return (void *)L"Failure: No such script";
        }
        std::wstring args;
        std::wstring spare;
        unsigned pos = cmd.FUN_004C1090(DAT_00AF029C, pos1);
        if (pos != 0xffffffff)
        {
            script = cmd.substr(0, pos);
        }
        else
        {
            pos = 0;
            script = cmd;
        }
        unsigned idx;
        if (pos < cmd.size && (idx = cmd.FUN_004C10C0(DAT_00AF029C, pos)) != 0xffffffff)
        {
            args = cmd.substr(idx, cmd.size - idx);
        }
        else
        {
            ((ECBase::ECString &)args).Assign(L"");
        }
        unsigned id = g_clientExoApp->player->controlledId;
        void *module = g_clientExoApp->GetModule()->ReturnThis();
        ScriptVariableTable *sb = (ScriptVariableTable *)((char *)module + 0x394);
        if (sb != 0)
        {
            struct
            {
                int value;
                int type;
            } nameBuf;
            nameBuf.value = 0;
            nameBuf.type = 0xf;
            sb->ForScript_SetLocalString(&nameBuf, &args, 0, true);
        }
        g_pVirtualMachine->RunScript(script, id, id != 0xffffffff, -1);
        return (void *)L"Success";
    }
fail:
    return (void *)L"FAILURE";
}
