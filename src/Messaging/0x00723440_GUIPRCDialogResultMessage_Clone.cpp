#include <windows.h>

namespace Messages {
class Message {
public:
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

class GUIPRCDialogResultMessage : public Messages::Message {
public:
    GUIPRCDialogResultMessage(const GUIPRCDialogResultMessage& other)
        : Messages::Message(other) {
        unk4 = other.unk4;
        unk8 = other.unk8;
    }
    virtual void* GetName();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual void Read_UInt(void* stream);

    int unk4;
    int unk8;
};

// FUNCTION: 0x00723440
void* GUIPRCDialogResultMessage::Clone()
{
    return new GUIPRCDialogResultMessage(*this);
}
