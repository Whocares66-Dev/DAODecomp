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
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
}

class UpdateLanguageSelectionMessage : public Messages::Message {
public:
    UpdateLanguageSelectionMessage(const UpdateLanguageSelectionMessage& other) : Messages::Message(other) {
        unk4 = other.unk4;
    }
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    void * GetType2();
    static Messages::ClassInfo s_classInfo;
    int unk4;
};

// FUNCTION: 0x0061A7F0
void * UpdateLanguageSelectionMessage::GetName()
{
    static std::wstring s_name(L"UpdateLanguageSelectionMessage");
    return &s_name;
}
