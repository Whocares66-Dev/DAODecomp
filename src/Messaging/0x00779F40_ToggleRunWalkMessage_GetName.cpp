namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
class GameMessage {
public:
    void* GetName();
};
}

class ToggleRunWalkMessage : public Messages::GameMessage {
public:
    virtual void * GetName();
};

// FUNCTION: 0x00779F40
void * ToggleRunWalkMessage::GetName()
{
    static std::wstring s_name(L"ToggleRunWalkMessage");
    return &s_name;
}
