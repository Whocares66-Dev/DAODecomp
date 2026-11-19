// Candidate for 0x005D4480 LoadExternalSaveMessage::LoadExternalSaveMessage_copy.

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
    virtual void * Clone();
    virtual void * InitType();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class LoadExternalSaveMessage : public Messages::Message {
public:
    LoadExternalSaveMessage();
    LoadExternalSaveMessage(const LoadExternalSaveMessage& other);
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual ~LoadExternalSaveMessage();
    virtual void Read_UInt(void* stream);
    virtual void vf18();
    virtual void * GetName();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    std::wstring name;
};

// FUNCTION: 0x005D4480
LoadExternalSaveMessage::LoadExternalSaveMessage(const LoadExternalSaveMessage& other) : Messages::Message(other), name(other.name)
{
}
