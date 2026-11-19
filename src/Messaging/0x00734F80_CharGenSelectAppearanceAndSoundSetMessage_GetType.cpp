#include <windows.h>

namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
};
}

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
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read(void *stream);
    static ClassInfo s_classInfo;
};

class GameMessage : public Message {
public:
    struct GetType {
        static unsigned int s_guard;
    };
    static ClassInfo s_classInfo;
};
}

class CharGenSelectAppearanceAndSoundSetMessage : public Messages::GameMessage {
public:
    CharGenSelectAppearanceAndSoundSetMessage();
    CharGenSelectAppearanceAndSoundSetMessage(const CharGenSelectAppearanceAndSoundSetMessage& other);
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual void vf10();
    virtual void Read(void *stream);

    int field_0x4;
    int field_0x8;
    std::wstring name;
    static Messages::ClassInfo s_classInfo;
};

unsigned int Messages::GameMessage::GetType::s_guard;

// FUNCTION: 0x00734F80
void * CharGenSelectAppearanceAndSoundSetMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}
