#pragma once
namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    wstring(const wchar_t* s);
    ~wstring();
    wchar_t* ptr;
    unsigned int len;
    unsigned int cap;
};
}
struct ClassInfo {
    void* type;
    ClassInfo* parent;
};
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
    virtual void Read_UInt(void* stream);
    static int s_instanceCount;
    static ClassInfo s_classInfo;
};
}
class BuyDownloadMessage : public Messages::Message {
public:
    struct GetType { static unsigned int s_guard; };
    BuyDownloadMessage();
    BuyDownloadMessage(const BuyDownloadMessage& other);
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();

    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
    static void* Create();
    std::wstring name;
    int pad1C[4];
};
