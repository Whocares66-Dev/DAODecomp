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
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
}

class EquipmentChangedMessage : public Messages::Message {
public:
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static Messages::ClassInfo s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
};

// FUNCTION: 0x007B1ED0
void * EquipmentChangedMessage::GetName()
{
    static std::wstring s_name(L"EquipmentChangedMessage");
    return &s_name;
}
