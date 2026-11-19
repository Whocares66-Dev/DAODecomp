// Candidate for 0x00A583F0 RIMTreeManager::SendRimLoaded. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
    char pad0[0x14];
};
}

namespace Messages {
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void*stream);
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

class RimLoadedMessage : public Messages::GameMessage {
public:
    RimLoadedMessage(const std::wstring& name);
    virtual void * GetName();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual ~RimLoadedMessage();
    virtual void Read_UInt(void*stream);
    std::wstring unk4;
    int unk18;
    int unk1C;
};

class RIMTreeManager : public Messages::Observable {
public:
    virtual ~RIMTreeManager();
    void SendRimLoaded(void* rimName);
};

// FUNCTION: 0x00A583F0
void RIMTreeManager::SendRimLoaded(void* rimName)
{
    RimLoadedMessage msg(*(const std::wstring*)rimName);
    NotifyObservers(&msg);
}
