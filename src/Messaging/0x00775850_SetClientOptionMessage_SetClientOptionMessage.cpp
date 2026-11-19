// Candidate for 0x00775850 SetClientOptionMessage::~SetClientOptionMessage. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int unk[7];
};
}

namespace Messages {
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read(void* stream);
};
}

class __declspec(novtable) SetClientOptionMessage : public Messages::Message {
public:
    SetClientOptionMessage();
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual ~SetClientOptionMessage();
    virtual void Read(void* stream);
    std::wstring name;
    std::wstring value;
};

// FUNCTION: 0x00775850
SetClientOptionMessage::~SetClientOptionMessage()
{
}
