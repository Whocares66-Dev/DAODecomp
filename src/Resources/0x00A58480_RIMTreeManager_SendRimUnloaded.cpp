// Candidate for 0x00A58480 RIMTreeManager::SendRimUnloaded.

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
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual ~Message();
    virtual void Read_UInt(void *stream);
};
class GameMessage : public Message {
public:
};
class IObservable {
public:
    virtual ~IObservable();
    virtual void AddObserver(void*observer) = 0;
    virtual void RemoveObserver(void*observer) = 0;
    virtual void NotifyObservers(void*arg) = 0;
};
class Observable : public IObservable {
public:
    virtual ~Observable();
    virtual void AddObserver(void*observer);
    virtual void RemoveObserver(void*observer);
    virtual void NotifyObservers(void*arg);
    int observers;
};
}

class RimUnloadedMessage : public Messages::GameMessage {
public:
    RimUnloadedMessage(const std::wstring& name);
    virtual void vf1C();
    virtual void * GetName();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual ~RimUnloadedMessage();
    virtual void Read_UInt(void *stream);
    std::wstring name;
    char pad0[0x20 - 0x14 + 0xc];
};

namespace Stub {
void DestroyMessage_WString_0x4();
}

class RIMTreeManager : public Messages::Observable {
public:
    virtual ~RIMTreeManager();
    void SendRimUnloaded(const std::wstring& rimName);
};

// FUNCTION: 0x00A58480
void RIMTreeManager::SendRimUnloaded(const std::wstring& rimName)
{
    RimUnloadedMessage msg(rimName);
    this->NotifyObservers(&msg);
}
