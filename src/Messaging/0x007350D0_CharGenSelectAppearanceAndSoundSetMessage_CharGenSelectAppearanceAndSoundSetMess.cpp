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
};

class GameMessage : public Message {
public:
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
};

// FUNCTION: 0x007350D0
CharGenSelectAppearanceAndSoundSetMessage::CharGenSelectAppearanceAndSoundSetMessage(const CharGenSelectAppearanceAndSoundSetMessage& other)
    : Messages::GameMessage(other), field_0x4(other.field_0x4), field_0x8(other.field_0x8), name(other.name)
{
}
