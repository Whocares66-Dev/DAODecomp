namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
class Message {
public:
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void * stream);
};
}

namespace GUI {
class ShowContainerGUIMessage : public Messages::Message {
public:
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void * stream);
    unsigned int container;
    unsigned char canAddItems;
};
}

// FUNCTION: 0x00608DB0
void * GUI::ShowContainerGUIMessage::GetName()
{
    static std::wstring s_name(L"ShowContainerGUIMessage");
    return &s_name;
}
