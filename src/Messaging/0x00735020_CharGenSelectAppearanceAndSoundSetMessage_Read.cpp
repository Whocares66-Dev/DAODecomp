#include <windows.h>

namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
};
}

class Archive {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5(void* p);
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8(void* p);
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11(void* p);
};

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

// FUNCTION: 0x00735020
void CharGenSelectAppearanceAndSoundSetMessage::Read(void *stream)
{
    ((Archive*)stream)->Slot8(&this->field_0x4);
    ((Archive*)stream)->Slot8(&this->field_0x8);
    ((Archive*)stream)->Slot5(&this->name);
}
