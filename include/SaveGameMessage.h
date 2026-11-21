#pragma once
namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring&);
    wstring(const wchar_t*);
    ~wstring();
    char data[28];
};
}
namespace Messages {
struct ClassInfo { void* name; ClassInfo* parent; };
class Message {
public:
    Message();
    Message(const Message&);
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read(void*);
    static int s_instanceCount;
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    __forceinline GameMessage() : Message() {}
    __forceinline GameMessage(const GameMessage& other) : Message(other) {}
    __forceinline void* GetType();
    static ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
};
}
class SaveGameMessage : public Messages::GameMessage {
public:
    SaveGameMessage();
    SaveGameMessage(const SaveGameMessage&);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read(void*);
    static void* Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
    int saveField4;
    int saveField8;
    std::wstring name;
};


