namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
class GameMessage {
public:
};
}

class AttachRuneToItemMessage : public Messages::GameMessage {
public:
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    unsigned int runeItemId;
    unsigned int slotIndex;
};

// FUNCTION: 0x0060AB50
void* AttachRuneToItemMessage::GetName()
{
    static std::wstring s_name(L"AttachRuneToItemMessage");
    return &s_name;
}
