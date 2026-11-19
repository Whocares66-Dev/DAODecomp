namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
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
    virtual void Slot8();
    virtual void Serialize(void* p);
};

namespace GUI {
class UpdateFloatyLayerStageSizeMessage : public Messages::Message {
public:
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual void Read(void* ar);
    int unk4;
    int unk8;
};
}

// FUNCTION: 0x00609010
void GUI::UpdateFloatyLayerStageSizeMessage::Read(void* ar)
{
    ((Archive*)ar)->Serialize(&this->unk4);
    ((Archive*)ar)->Serialize(&this->unk8);
}
