#pragma once
namespace Messages {
struct ClassInfo { void* name; ClassInfo* parent; };
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read(void* stream);
    static ClassInfo s_classInfo;
};
}
namespace GUI {
class UpdateFloatyLayerStageSizeMessage : public Messages::Message {
public:
    UpdateFloatyLayerStageSizeMessage() : unk4(0), unk8(0) {}
    static UpdateFloatyLayerStageSizeMessage* Create();
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual void Read(void* ar);
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
    int unk4;
    int unk8;
};
}

