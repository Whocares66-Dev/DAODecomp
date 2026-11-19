namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
    int buf[4];
    unsigned int size;
    unsigned int capacity;
};
}

namespace Messages {
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read(void* stream);
};
}

class ShowItemExamineMessage : public Messages::Message {
public:
    ShowItemExamineMessage();
    ShowItemExamineMessage(const ShowItemExamineMessage& other);
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual ~ShowItemExamineMessage();
    virtual void Read(void* stream);
    std::wstring name;
    int unk1C;
    bool flag20;
    bool flag21;
};

// FUNCTION: 0x0071FED0
void* ShowItemExamineMessage::Clone()
{
    return new ShowItemExamineMessage(*this);
}
