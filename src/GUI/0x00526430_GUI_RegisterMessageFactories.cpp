#include "ECBase/ECString.h"
// Candidate for 0x00526430 GUI::RegisterMessageFactories.



namespace GUI {
class PrintToConsoleMessage;
class PrintToLogMessage;
class PrintToLogWindowMessage;
class RunConsoleCommandMessage;
class RunClientScriptMessage;
class RunScriptMessage;
class SetCursorMessage;
}

class MessageFactoryRegistry {
public:
    static MessageFactoryRegistry* Get();
    template<class T> void RegisterText(const ECBase::ECString& name);
};

template<> void MessageFactoryRegistry::RegisterText<GUI::PrintToConsoleMessage>(const ECBase::ECString& name);
template<> void MessageFactoryRegistry::RegisterText<GUI::PrintToLogMessage>(const ECBase::ECString& name);
template<> void MessageFactoryRegistry::RegisterText<GUI::PrintToLogWindowMessage>(const ECBase::ECString& name);
template<> void MessageFactoryRegistry::RegisterText<GUI::RunConsoleCommandMessage>(const ECBase::ECString& name);
template<> void MessageFactoryRegistry::RegisterText<GUI::RunClientScriptMessage>(const ECBase::ECString& name);
template<> void MessageFactoryRegistry::RegisterText<GUI::RunScriptMessage>(const ECBase::ECString& name);
template<> void MessageFactoryRegistry::RegisterText<GUI::SetCursorMessage>(const ECBase::ECString& name);

namespace GUI {

// FUNCTION: 0x00526430
void RegisterMessageFactories()
{
    {
        MessageFactoryRegistry::Get()->RegisterText<PrintToConsoleMessage>(L"PrintToConsoleMessage");
    }
    {
        MessageFactoryRegistry::Get()->RegisterText<PrintToLogMessage>(L"PrintToLogMessage");
    }
    {
        MessageFactoryRegistry::Get()->RegisterText<PrintToLogWindowMessage>(L"PrintToLogWindowMessage");
    }
    {
        MessageFactoryRegistry::Get()->RegisterText<RunConsoleCommandMessage>(L"RunConsoleCommandMessage");
    }
    {
        MessageFactoryRegistry::Get()->RegisterText<RunClientScriptMessage>(L"RunClientScriptMessage");
    }
    {
        MessageFactoryRegistry::Get()->RegisterText<RunScriptMessage>(L"RunScriptMessage");
    }
    {
        MessageFactoryRegistry::Get()->RegisterText<SetCursorMessage>(L"SetCursorMessage");
    }
}

}
