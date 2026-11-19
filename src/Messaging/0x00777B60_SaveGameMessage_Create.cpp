// Candidate for 0x00777B60 SaveGameMessage::Create.

namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
};
}

namespace Messages {
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read(void* stream);
    static int s_instanceCount;
};
}

class SaveGameMessage : public Messages::Message {
public:
    SaveGameMessage();
    SaveGameMessage(const SaveGameMessage& other);
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf10();
    virtual void Read(void* stream);
    static void* Create();
    int saveField4;
    int saveField8;
    std::wstring name;
    int unk1C[6];
};

// FUNCTION: 0x00777B60
void* SaveGameMessage::Create()
{
    return new SaveGameMessage();
}
