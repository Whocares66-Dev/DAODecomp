namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

extern "C" int __cdecl atexit(void (__cdecl* func)(void));

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message() {}
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
};
}

class RefreshTacticsDataMessage : public Messages::GameMessage {
public:
    RefreshTacticsDataMessage(const RefreshTacticsDataMessage& o) : Messages::GameMessage(o) {
        unk4 = o.unk4;
    }
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void Read_UInt(void* stream);
    static Messages::ClassInfo s_classInfo;
    int unk4;
};

// FUNCTION: 0x007ACB50
void * RefreshTacticsDataMessage::GetName()
{
    static std::wstring s_name(L"RefreshTacticsDataMessage");
    return &s_name;
}
