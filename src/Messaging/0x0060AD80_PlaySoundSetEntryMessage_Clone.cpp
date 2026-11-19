// Candidate for 0x0060AD80 PlaySoundSetEntryMessage::Clone. Check: python tools/daocheck.py <this file>

namespace Messages {
class Message {
public:
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
class GameMessage : public Message {
public:
};
}

class PlaySoundSetEntryMessage : public Messages::GameMessage {
public:
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void vf0C();
    virtual void Read_UInt(void* stream);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();

    int soundSetId;
};

// FUNCTION: 0x0060AD80
void* PlaySoundSetEntryMessage::Clone()
{
    PlaySoundSetEntryMessage* p = new PlaySoundSetEntryMessage(*this);
    return p;
}
