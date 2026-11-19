namespace std {
struct wstring {
    wstring();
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
    Message();
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
}

namespace GUI {
class StartDraggingMessage : public Messages::Message {
public:
    StartDraggingMessage() : Messages::Message(), unk4(0.0f), unk8(0.0f) {}
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    static void* CreateDefault();
    float unk4;
    float unk8;
};
}

// FUNCTION: 0x0060A160
void* GUI::StartDraggingMessage::GetName()
{
    static std::wstring s_name(L"StartDraggingMessage");
    return &s_name;
}
