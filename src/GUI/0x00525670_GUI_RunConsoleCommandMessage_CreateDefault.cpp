namespace Messages {
struct ClassInfo {
    void* name;
    ClassInfo* parent;
};
class Message {
public:
    Message();
    virtual int GetType();
    virtual Message* Clone();
    virtual void InitType();
    virtual ~Message();
    virtual void Read(void* ar);
};
}

namespace GUI {
class GUIMessage : public Messages::Message {
public:
};

class RunConsoleCommandMessage : public GUI::GUIMessage {
public:
    RunConsoleCommandMessage();
    virtual int GetType();
    virtual Messages::Message* Clone();
    virtual void InitType();
    virtual ~RunConsoleCommandMessage();
    virtual void Read(void* ar);
    static void* CreateDefault();
    int pad[7];
};
}

// FUNCTION: 0x00525670
void* GUI::RunConsoleCommandMessage::CreateDefault()
{
    return new RunConsoleCommandMessage();
}
