namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
class GameMessage {
public:
    virtual void * GetName();
};
}

class SetFullScreenGUIMessage : public Messages::GameMessage {
public:
    virtual void * GetName();
};

// FUNCTION: 0x0060A6F0
void * SetFullScreenGUIMessage::GetName()
{
    static std::wstring s_name(L"SetFullScreenGUIMessage");
    return &s_name;
}
