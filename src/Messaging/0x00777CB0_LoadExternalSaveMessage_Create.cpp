namespace std {
class wstring {
public:
    wstring();
    ~wstring();
};
}

namespace Messages {
class Message {
public:
    Message();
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
    static void * Create();
    std::wstring name;
    int pad[6];
};

// FUNCTION: 0x00777CB0
void * LoadExternalSaveMessage::Create()
{
    return new LoadExternalSaveMessage();
}
