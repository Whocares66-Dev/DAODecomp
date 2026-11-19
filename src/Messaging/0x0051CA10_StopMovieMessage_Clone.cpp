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

void* operator_new(unsigned int size);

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
    StopMovieMessage(const StopMovieMessage& source);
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

// FUNCTION: 0x0051CA10
void * StopMovieMessage::Clone()
{
    return new StopMovieMessage(*this);
}
