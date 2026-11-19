struct ClassInfo {
    int id;
    ClassInfo* parent;
};

namespace std {
class wstring {
public:
    wstring(const wstring& other);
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
    StopMovieMessage(const std::wstring& source);
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf10();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
    std::wstring text;
};

// FUNCTION: 0x0051B130
StopMovieMessage::StopMovieMessage(const std::wstring& source) : Messages::Message(), text(source)
{
}
