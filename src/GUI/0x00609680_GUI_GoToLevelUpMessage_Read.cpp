namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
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
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13(void* p);
};

namespace GUI {
class GoToLevelUpMessage {
public:
    void InitType();
    void* GetType();
    void* GetName();
    virtual void Read(void* ar);
    static Messages::ClassInfo s_classInfo;
    struct GetType {
        static unsigned int s_guard;
    };
    int unk0;
    int unk4;
    int unk8;
};
}

// FUNCTION: 0x00609680
void GUI::GoToLevelUpMessage::Read(void* ar)
{
    ((Archive*)ar)->Slot8(&this->unk0);
    ((Archive*)ar)->Slot13(&this->unk4);
}
