namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

void FUN_00AD8660();

namespace Messages {
class GameMessage {
public:
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual void vf10();
    virtual void Read_UInt(void* stream);
};
}

class ValidateActionMessage : public Messages::GameMessage {
public:
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
};

// FUNCTION: 0x007ACC30
void* ValidateActionMessage::GetName()
{
    static std::wstring s_name(L"ValidateActionMessage");
    return &s_name;
}
