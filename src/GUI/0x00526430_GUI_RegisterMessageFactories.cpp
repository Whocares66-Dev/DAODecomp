// Candidate for 0x00526430 GUI::RegisterMessageFactories.

namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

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
    template<class T> void RegisterText(const std::wstring& name);
};

template<> void MessageFactoryRegistry::RegisterText<GUI::PrintToConsoleMessage>(const std::wstring& name);
template<> void MessageFactoryRegistry::RegisterText<GUI::PrintToLogMessage>(const std::wstring& name);
template<> void MessageFactoryRegistry::RegisterText<GUI::PrintToLogWindowMessage>(const std::wstring& name);
template<> void MessageFactoryRegistry::RegisterText<GUI::RunConsoleCommandMessage>(const std::wstring& name);
template<> void MessageFactoryRegistry::RegisterText<GUI::RunClientScriptMessage>(const std::wstring& name);
template<> void MessageFactoryRegistry::RegisterText<GUI::RunScriptMessage>(const std::wstring& name);
template<> void MessageFactoryRegistry::RegisterText<GUI::SetCursorMessage>(const std::wstring& name);

namespace GUI {

// FUNCTION: 0x00526430
void RegisterMessageFactories()
{
    {
        std::wstring name(L"PrintToConsoleMessage");
        MessageFactoryRegistry::Get()->RegisterText<PrintToConsoleMessage>(name);
    }
    {
        std::wstring name(L"PrintToLogMessage");
        MessageFactoryRegistry::Get()->RegisterText<PrintToLogMessage>(name);
    }
    {
        std::wstring name(L"PrintToLogWindowMessage");
        MessageFactoryRegistry::Get()->RegisterText<PrintToLogWindowMessage>(name);
    }
    {
        std::wstring name(L"RunConsoleCommandMessage");
        MessageFactoryRegistry::Get()->RegisterText<RunConsoleCommandMessage>(name);
    }
    {
        std::wstring name(L"RunClientScriptMessage");
        MessageFactoryRegistry::Get()->RegisterText<RunClientScriptMessage>(name);
    }
    {
        std::wstring name(L"RunScriptMessage");
        MessageFactoryRegistry::Get()->RegisterText<RunScriptMessage>(name);
    }
    {
        std::wstring name(L"SetCursorMessage");
        MessageFactoryRegistry::Get()->RegisterText<SetCursorMessage>(name);
    }
}

}
