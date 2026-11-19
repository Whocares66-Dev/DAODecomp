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
    int pad[6];
    static Messages::ClassInfo s_classInfo;
    static void * Create();
};

// FUNCTION: 0x007364A0
void * CharGenSelectAppearanceAndSoundSetMessage::Clone()
{
    return new CharGenSelectAppearanceAndSoundSetMessage(*this);
}
