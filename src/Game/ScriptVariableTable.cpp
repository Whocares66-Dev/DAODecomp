#include "ScriptVariableTable.h"
#include "CScriptEvent.h"
#include "Command.h"
#include "CScriptLocation.h"
#include "CGameEffect.h"

template __declspec(noinline) void std::vector<ScriptVariable>::push_back(const ScriptVariable &value);
template <> std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::basic_string();
template <> std::basic_string<wchar_t, std::char_traits<wchar_t>, ECMemory::StringAllocator<wchar_t> >::basic_string();

// FUNCTION: 0x00703A00
ScriptVariable *ScriptVariableTable::CreateVariable(void *name, unsigned char type)
{
    ScriptVariable local;
    local.id = *static_cast<ScriptVariableKey *>(name);
    local.type = type;
    local.value = 0;
    local.flag = 0;
    switch (type)
    {
    case 3:
        local.value = new std::wstring();
        break;
    case 5:
        local.value = new CScriptLocation();
        break;
    case 8:
        local.value = new CScriptEvent();
        break;
    case 9:
        local.value = new Command();
        break;
    case 10:
        local.value = new CGameEffect(0);
        break;
    case 11:
        local.value = new CGameEffect(0);
        break;
    case 12: {
        struct PoolStringBox : ECBase::PoolString
        {
            __forceinline PoolStringBox()
            {
            }
        };
        local.value = new PoolStringBox();
        break;
    }
    }
    byType[type].push_back(local);
    return &byType[type].Back();
}
