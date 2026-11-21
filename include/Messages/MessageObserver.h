#pragma once

namespace std {
template<class T> struct vector {
    int pad[4];
    vector(const vector& other);
    ~vector();
};
}

namespace Messages {
struct ClassInfo {
    void* unk0;
    void* parent;
};

class MessageReceiver {
public:
    static ClassInfo s_classInfo;
    MessageReceiver();
    MessageReceiver(const MessageReceiver& source);
    virtual ClassInfo* GetClassInfo();
    virtual void* Clone() = 0;
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int unk4;
};

class Observer {
public:
    Observer();
    Observer(const std::vector<unsigned int>& other) : observed(other) {}
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    std::vector<unsigned int> observed;
};

class MessageObserver : public MessageReceiver, public Observer {
public:
    static ClassInfo s_classInfo;
    MessageObserver();
    MessageObserver(const MessageObserver& source);
    virtual ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}
