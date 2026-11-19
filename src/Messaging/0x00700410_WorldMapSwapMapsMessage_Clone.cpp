// Candidate for 0x00700410 WorldMapSwapMapsMessage::Clone.

void* operator_new(unsigned int size);

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message();
    Message(const Message& other);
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
    WorldMapSwapMapsMessage(const WorldMapSwapMapsMessage& other) : Messages::GameMessage(other) {}
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x00700410
void* WorldMapSwapMapsMessage::Clone()
{
    return new WorldMapSwapMapsMessage(*this);
}
