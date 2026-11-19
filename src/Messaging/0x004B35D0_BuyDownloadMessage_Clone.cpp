namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    wchar_t* ptr;
    unsigned int len;
    unsigned int cap;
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
    static int s_instanceCount;
};
}

class BuyDownloadMessage : public Messages::Message {
public:
    BuyDownloadMessage();
    BuyDownloadMessage(const BuyDownloadMessage& other);
    virtual void * GetName();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf10();
    virtual void Read_UInt(void* stream);
    std::wstring name;
    int pad1C[4];
    static void* Create();
};

// FUNCTION: 0x004B35D0
void* BuyDownloadMessage::Clone()
{
    return new BuyDownloadMessage(*this);
}
