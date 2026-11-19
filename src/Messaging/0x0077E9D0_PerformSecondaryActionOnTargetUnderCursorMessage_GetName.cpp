namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
    int unk[7];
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

class PerformSecondaryActionOnTargetUnderCursorMessage : public Messages::GameMessage {
public:
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x0077E9D0
void* PerformSecondaryActionOnTargetUnderCursorMessage::GetName()
{
    static std::wstring s_name(L"PerformSecondaryActionOnTargetUnderCursorMessage");
    return &s_name;
}
