// Candidate for 0x0051B130 StopMovieMessage::StopMovieMessage. Check: python tools/daocheck.py <this file>

struct ClassInfo {
    int id;
    ClassInfo* parent;
};

namespace std {
class wstring {
public:
    void* wstring_copy(void* source);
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
    StopMovieMessage(void* source);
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
StopMovieMessage::StopMovieMessage(void* source) : Messages::Message()
{
    text.wstring_copy(source);
}
