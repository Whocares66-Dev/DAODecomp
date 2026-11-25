#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include <string>
template<> std::basic_string<wchar_t>::basic_string();
template<> std::basic_string<wchar_t>::basic_string(const std::basic_string<wchar_t>&);
template<> std::basic_string<wchar_t>::~basic_string();



class CCModule {
public:
    void SetSharedCharAreaName(std::wstring name);
    void SetSharedChar2DAName(std::wstring name);
};

#include "CClientExoApp.h"




// FUNCTION: 0x0065F8F0
int ScriptCommand::SETSHAREDCHARAREANAME(int, int)
{
    std::wstring a;
    std::wstring b;
    if (g_pVirtualMachine->StackPopString((ECBase::ECString *)&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString((ECBase::ECString *)&b) == 0)
        return -639;
    if (g_clientExoApp->GetModule() != 0) {
        g_clientExoApp->GetModule()->SetSharedCharAreaName(a);
        g_clientExoApp->GetModule()->SetSharedChar2DAName(b);
    }
    return 0;
}
