#pragma once
namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring&);
    wstring(const wchar_t*);
    ~wstring();
    int pad[7];
};
}
namespace Messages {
struct ClassInfo { void* name; ClassInfo* parent; };
class Message {
public:
    Message();
    Message(const Message&);
    static ClassInfo s_classInfo;
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read(void*);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
};
class __declspec(novtable) GameMessage : public Message {
public:
    GameMessage() : Message() {}
    GameMessage(const GameMessage& other) : Message(other) {}
    static ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
};
}
class TakeScreenshotMessage : public Messages::GameMessage {
public:
    TakeScreenshotMessage();
    TakeScreenshotMessage(const TakeScreenshotMessage&);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~TakeScreenshotMessage();
    virtual void Read(void*);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
    static void* Create();
    bool flag4;
    std::wstring name8, name24, name40, name5c;
};



class Archive {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5(void* p);
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13(void* p);
};
