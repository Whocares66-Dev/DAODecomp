#include <windows.h>

namespace std
{
class wstring
{
  public:
    wchar_t pad[14];
    wstring();
    ~wstring();
    void insert(std::wstring *str, unsigned int index);
};
} // namespace std

class CVirtualMachine
{
  public:
    int StackPopInteger(int *value);
    int StackPopString(std::wstring *value);
    int StackPushString(std::wstring *s);
};

extern CVirtualMachine *g_pVirtualMachine;

class ScriptCommand
{
  public:
    int INSERTSTRING(int, int);
};

// FUNCTION: 0x006502B0
int ScriptCommand::INSERTSTRING(int, int)
{
    std::wstring b;
    std::wstring a;
    int idx;
    if (g_pVirtualMachine->StackPopString(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&b) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    a.insert(&b, idx);
    if (g_pVirtualMachine->StackPushString(&a) == 0)
        return -638;
    return 0;
}
