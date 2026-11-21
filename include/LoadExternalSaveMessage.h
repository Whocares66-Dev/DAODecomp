#pragma once
namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    wstring(const wchar_t* s);
    ~wstring();
};
}
namespace Messages {
struct ClassInfo { void* name; ClassInfo* parent; };
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    __forceinline GameMessage() : Message() {}
    __forceinline GameMessage(const GameMessage& other) : Message(other) {}
    struct GetType { static unsigned int s_guard; };
    static ClassInfo s_classInfo;
};
}
class LoadExternalSaveMessage : public Messages::GameMessage {
public:
    LoadExternalSaveMessage();
    LoadExternalSaveMessage(const LoadExternalSaveMessage& other);
    virtual void * GetType();
    struct GetType { static unsigned int s_guard; };
    virtual void * Clone();
    virtual void * InitType();
    virtual ~LoadExternalSaveMessage();
    virtual void Read_UInt(void* stream);
    virtual void vf18();
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    static Messages::ClassInfo s_classInfo;
    static void * Create();
    std::wstring name;
    int pad[6];
};


