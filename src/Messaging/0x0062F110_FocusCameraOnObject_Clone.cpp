// Candidate for 0x0062F110 FocusCameraOnObject::Clone.

namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message(const Message& other);
    virtual void* GetType();
    virtual void* Clone();
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
};
}

class FocusCameraOnObject : public Messages::GameMessage {
public:
    FocusCameraOnObject(const FocusCameraOnObject& other) : Messages::GameMessage(other) {
        unk4 = other.unk4;
    }
    virtual void* GetType();
    virtual void* Clone();
    int unk4;
    static Messages::ClassInfo s_classInfo;
};

// FUNCTION: 0x0062F110
void* FocusCameraOnObject::Clone()
{
    return new FocusCameraOnObject(*this);
}
