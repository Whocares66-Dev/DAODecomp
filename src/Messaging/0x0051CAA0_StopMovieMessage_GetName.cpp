struct ClassInfo {
    int id;
    ClassInfo* parent;
};

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring() {}
};
}

namespace Messages {
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
    // sizeof = 0x4
};
}

class StopMovieMessage : public Messages::Message {
public:
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf10();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
    std::wstring text;
    int pad[6];
};

// FUNCTION: 0x0051CAA0
void * StopMovieMessage::GetName()
{
    static std::wstring s_name(L"StopMovieMessage");
    return &s_name;
}
