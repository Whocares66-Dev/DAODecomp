namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int unk[7];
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
    virtual void Read(void* stream);
};
}

class Archive {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Serialize(void* p);
};

class SetClientOptionMessage : public Messages::Message {
public:
    SetClientOptionMessage();
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual ~SetClientOptionMessage();
    virtual void Read(void* stream);
    std::wstring name;
    std::wstring value;
};

// FUNCTION: 0x007757A0
void SetClientOptionMessage::Read(void* stream)
{
    ((Archive*)stream)->Serialize(&this->name);
    ((Archive*)stream)->Serialize(&this->value);
}
