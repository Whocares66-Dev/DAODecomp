// Candidate for 0x00776990 WorldMapSwapMapsMessage::Create.

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
};
}

class WorldMapSwapMapsMessage : public Messages::GameMessage {
public:
    WorldMapSwapMapsMessage() {}
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static Messages::Message* Create();
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x00776990
Messages::Message* WorldMapSwapMapsMessage::Create()
{
    return new WorldMapSwapMapsMessage();
}
