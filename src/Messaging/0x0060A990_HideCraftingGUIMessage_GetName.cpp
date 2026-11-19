// Candidate for 0x0060A990 HideCraftingGUIMessage::GetName.

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    static ClassInfo s_classInfo;
};
class GameMessage {
public:
    static ClassInfo s_classInfo;
};
}

class HideCraftingGUIMessage : public Messages::GameMessage {
public:
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void* GetName();
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x0060A990
void* HideCraftingGUIMessage::GetName()
{
    static std::wstring s_name(L"HideCraftingGUIMessage");
    return &s_name;
}
