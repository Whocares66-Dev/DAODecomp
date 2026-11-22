#pragma once
namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
    int pad[6];
};
}
namespace Messages {
struct ClassInfo { int id; ClassInfo* parent; };
class Message {
public:
    Message();
    Message(const Message& other);
    virtual ClassInfo* GetType();
    virtual Message* Clone();
    virtual void InitType();
    virtual void vf0C(); // Slot 3: folded Stub::NoOp.
    virtual ~Message();
    virtual void Read(void* ar);
    static ClassInfo s_classInfo;
};
}
namespace GUI {
class __declspec(novtable) GUIMessage : public Messages::Message {
public:
    __forceinline Messages::ClassInfo* GetType() {
        static unsigned int s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        return &s_classInfo;
    }
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
};
class RunConsoleCommandMessage : public GUIMessage {
public:
    RunConsoleCommandMessage();
    RunConsoleCommandMessage(const RunConsoleCommandMessage& other);
    virtual Messages::ClassInfo* GetType();
    virtual Messages::Message* Clone();
    virtual void InitType();
    virtual ~RunConsoleCommandMessage();
    virtual void Read(void* ar);
    static void* CreateDefault();
    std::wstring text;
    int unk1C;
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
};
}

class Archive {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Serialize(void* p);
};

