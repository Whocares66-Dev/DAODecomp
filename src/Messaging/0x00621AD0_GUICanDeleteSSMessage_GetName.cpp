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
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
}

class GUICanDeleteSSMessage : public Messages::Message {
public:
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    unsigned char flag4;
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x00621AD0
void* GUICanDeleteSSMessage::GetName()
{
    static std::wstring s_name(L"GUICanDeleteSSMessage");
    return &s_name;
}
