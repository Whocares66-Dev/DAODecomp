namespace std {
class wstring {
public:
    ~wstring();
    int data[7];
};
}

namespace Messages {
class Message {
public:
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
};
}

namespace GUI {
class GUIMessage : public Messages::Message {
public:
};

class __declspec(novtable) PrintToLogWindowMessage : public GUI::GUIMessage {
public:
    virtual void* GetType();
    virtual void* Clone();
    virtual void* InitType();
    virtual ~PrintToLogWindowMessage();
    virtual void Read(void* archive);
    std::wstring text4;
    std::wstring text20;
};
}

// FUNCTION: 0x00518460
GUI::PrintToLogWindowMessage::~PrintToLogWindowMessage()
{
}
