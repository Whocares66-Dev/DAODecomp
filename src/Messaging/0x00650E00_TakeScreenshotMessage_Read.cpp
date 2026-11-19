namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[7];
};
}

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

namespace Messages {
class Message {
public:
    Message();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
};
}

class TakeScreenshotMessage : public Messages::Message {
public:
    TakeScreenshotMessage();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~TakeScreenshotMessage();
    virtual void Read(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    bool flag4;
    std::wstring name8;
    std::wstring name24;
    std::wstring name40;
    std::wstring name5c;
};

// FUNCTION: 0x00650E00
void TakeScreenshotMessage::Read(void* stream)
{
    ((Archive*)stream)->Slot13(&this->flag4);
    ((Archive*)stream)->Slot5(&this->name8);
    ((Archive*)stream)->Slot5(&this->name24);
    ((Archive*)stream)->Slot5(&this->name40);
    ((Archive*)stream)->Slot5(&this->name5c);
}
