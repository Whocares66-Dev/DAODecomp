namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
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
    virtual void Slot9(void* p);
};

namespace Messages {
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read(void* stream);
    static int s_instanceCount;
};
}

class SaveGameMessage : public Messages::Message {
public:
    SaveGameMessage();
    SaveGameMessage(const SaveGameMessage& other);
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf10();
    virtual void Read(void* stream);
    int saveField4;
    int saveField8;
    std::wstring name;
    int unk1C[6];
};

// FUNCTION: 0x005D4210
void SaveGameMessage::Read(void* stream)
{
    Archive* ar = (Archive*)stream;
    ar->Slot9(&this->saveField4);
    ar->Slot9(&this->saveField8);
    ar->Slot5(&this->name);
}
