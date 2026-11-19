namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& source);
    ~wstring();
    int pad[7];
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
    virtual void* GetType();
    virtual void* Clone() = 0;
    virtual void* InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static ClassInfo s_classInfo;
};
class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
};
}

class EnableKeyRemappingMessage : public Messages::GameMessage {
public:
    EnableKeyRemappingMessage();
    EnableKeyRemappingMessage(const EnableKeyRemappingMessage& other);
    virtual void* GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual ~EnableKeyRemappingMessage();
    virtual void Read_UInt(void* stream);
    static Messages::ClassInfo s_classInfo;
    std::wstring name;
    int unk20;
};

// FUNCTION: 0x00775D80
EnableKeyRemappingMessage::EnableKeyRemappingMessage(const EnableKeyRemappingMessage& other)
    : Messages::GameMessage(other), name(other.name)
{
    unk20 = other.unk20;
}
