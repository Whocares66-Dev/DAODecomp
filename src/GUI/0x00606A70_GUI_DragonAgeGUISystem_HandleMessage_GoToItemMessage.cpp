namespace std {
class wstring {
public:
    int pad0[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class SetFullScreenGUIMessage {
public:
    int pad0[8];
    SetFullScreenGUIMessage(const std::wstring& n);
    ~SetFullScreenGUIMessage();
};

class Messages {
public:
    static bool Send(void* param_1, void* param_2);
};

namespace GUI {
class DragonAgeGUISystem {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~DragonAgeGUISystem();
    bool HandleMessage_GoToItemMessage(void* message);
};
}

// FUNCTION: 0x00606A70
bool GUI::DragonAgeGUISystem::HandleMessage_GoToItemMessage(void* message)
{
    std::wstring name(L"Inventory");
    {
        Messages::Send(&SetFullScreenGUIMessage(name), this);
    }
    return true;
}
