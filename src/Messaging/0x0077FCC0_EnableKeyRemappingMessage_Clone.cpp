namespace std {
struct wstring {
    wstring();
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
    virtual void * GetType();
    virtual void * Clone();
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

class EnableKeyRemappingMessage : public Messages::GameMessage {
public:
    EnableKeyRemappingMessage();
    EnableKeyRemappingMessage(const EnableKeyRemappingMessage& other);
    virtual void * GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void * GetType();
    virtual void * Clone();
    virtual void * InitType();
    virtual ~EnableKeyRemappingMessage();
    virtual void Read_UInt(void* stream);
    static Messages::ClassInfo s_classInfo;
    std::wstring name;
    int unk20;
};

// FUNCTION: 0x0077FCC0
void * EnableKeyRemappingMessage::Clone()
{
    return new EnableKeyRemappingMessage(*this);
}
