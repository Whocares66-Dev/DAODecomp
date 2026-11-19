// Candidate for 0x00619740 UpdateCountrySelectionMessage::Create.

namespace Messages {
class Message {
public:
    Message();
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class UpdateCountrySelectionMessage : public Messages::Message {
public:
    UpdateCountrySelectionMessage() : Messages::Message() {
        unk4 = 0;
    }
    UpdateCountrySelectionMessage(const UpdateCountrySelectionMessage& other) : Messages::Message(other) {
        unk4 = other.unk4;
    }
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);
    static void* Create();
    int unk4;
};

// FUNCTION: 0x00619740
void* UpdateCountrySelectionMessage::Create()
{
    return new UpdateCountrySelectionMessage();
}
