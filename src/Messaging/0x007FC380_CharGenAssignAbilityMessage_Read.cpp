namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual void vf10();
    virtual void Read(void* stream);
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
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
    virtual void Slot8(void* p);
    virtual void Slot9(void* p);
};

class CharGenAssignAbilityMessage : public Messages::GameMessage {
public:
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read(void* stream);
    static Messages::ClassInfo s_classInfo;
    int unk4;
    int unk8;
    int unkC;
};

// FUNCTION: 0x007FC380
void CharGenAssignAbilityMessage::Read(void* stream)
{
    ((Archive*)stream)->Slot8(&this->unk4);
    ((Archive*)stream)->Slot9(&this->unk8);
    ((Archive*)stream)->Slot9(&this->unkC);
}
